"""AutoMake: catálogo auditável e checkout reproduzível de fontes da comunidade.

Somente download de código-fonte: NUNCA executa/builda scripts do upstream.
A licença de cada projeto deve ser revisada antes de integrar ou distribuir.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import stat
import shutil
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_CATALOG = ROOT / "deps" / "dependencies.lock.json"
GROUPS = {"core", "media", "graphics", "ai", "heavy"}
ID_RE = re.compile(r"^[a-z][a-z0-9-]{1,39}$")
REPO_RE = re.compile(r"^[a-zA-Z0-9_.-]+/[a-zA-Z0-9_.-]+$")
REF_RE = re.compile(r"^[a-zA-Z0-9_.-]+$")
SHA_RE = re.compile(r"^[0-9a-f]{40}$")


class DependencyError(ValueError):
    pass


def load_catalog(path=DEFAULT_CATALOG):
    """Carrega e valida os 22 pins sem depender da rede."""
    raw = json.loads(Path(path).read_text(encoding="utf-8"))
    if not isinstance(raw, dict) or raw.get("schemaVersion") != 1:
        raise DependencyError("Versão do catálogo inválida")
    entries = raw.get("dependencies")
    if not isinstance(entries, list) or not entries or len(entries) > 128:
        raise DependencyError("Catálogo vazio ou grande demais")
    used_ids = set()
    for item in entries:
        if not isinstance(item, dict):
            raise DependencyError("Entrada de dependência inválida")
        name, repo, ref, sha = (item.get(k) for k in ("id", "repository", "ref", "sha"))
        if not isinstance(name, str) or not ID_RE.fullmatch(name) or name in used_ids:
            raise DependencyError(f"Nome inseguro ou duplicado: {name!r}")
        used_ids.add(name)
        if not isinstance(repo, str) or not REPO_RE.fullmatch(repo) or ".." in repo:
            raise DependencyError(f"Repositório inseguro: {repo!r}")
        if not isinstance(ref, str) or not REF_RE.fullmatch(ref):
            raise DependencyError(f"Ref inválido em {name}")
        if not isinstance(sha, str) or not SHA_RE.fullmatch(sha):
            raise DependencyError(f"Commit SHA inválido em {name}")
        if item.get("group") not in GROUPS:
            raise DependencyError(f"Grupo inválido em {name}")
        if type(item.get("download")) is not bool or type(item.get("licenseReview")) is not bool:
            raise DependencyError(f"Flags inválidas em {name}")
        if not isinstance(item.get("license"), str) or not item["license"]:
            raise DependencyError(f"Licença ausente em {name}")
    return raw


def select_sources(catalog, group=None, name=None, include_heavy=False):
    items = catalog["dependencies"]
    if group is not None and group not in GROUPS:
        raise DependencyError(f"Grupo desconhecido: {group}")
    if name is not None and name not in {d["id"] for d in items}:
        raise DependencyError(f"Dependência desconhecida: {name}")
    selected = [d for d in items if (group is None or d["group"] == group)
                and (name is None or d["id"] == name)
                and (d["download"] or include_heavy)]
    if not selected:
        raise DependencyError("Nenhuma dependência selecionada")
    return selected


def _git(args, timeout=900):
    env = dict(os.environ, GIT_TERMINAL_PROMPT="0", GIT_OPTIONAL_LOCKS="0")
    try:
        proc = subprocess.run(
            ["git", *args], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            text=True, encoding="utf-8", errors="replace", timeout=timeout,
            check=False, env=env
        )
    except (OSError, subprocess.TimeoutExpired) as exc:
        raise DependencyError(f"Git indisponível/falhou: {exc}") from exc
    if proc.returncode != 0:
        raise DependencyError(f"git falhou: {' '.join(args[:3])}: {proc.stdout[-1500:]}")
    return proc.stdout.strip()


def _remove_readonly(func, name, error):
    """Git para Windows pode marcar arquivos de pack como read-only."""
    os.chmod(name, stat.S_IWRITE)
    func(name)


def _remove_tree(path):
    if path.exists():
        shutil.rmtree(path, onerror=_remove_readonly)


def download_source(entry, destination, strip_git=False):
    """Busca uma SHA imutável em GitHub; mantém externos fora da árvore versionada."""
    root = Path(destination).resolve()
    root.mkdir(parents=True, exist_ok=True)
    target = root / entry["id"]
    if target.exists() or target.is_symlink():
        raise DependencyError(f"Diretório já existe (não sobrescrever): {target}")

    staging = Path(tempfile.mkdtemp(prefix=".automake-src-", dir=root))
    origin = "https://github.com/" + entry["repository"] + ".git"
    try:
        _git(["init", "-q", str(staging)])
        _git(["-C", str(staging), "remote", "add", "origin", origin])
        try:
            _git(["-C", str(staging), "fetch", "--depth", "1", "--no-tags",
                  "origin", entry["sha"]])
        except DependencyError:
            # Algumas configurações remotas não permitem fetch direto por SHA.
            # O fallback só é aceito se o HEAD for exatamente a SHA fixada.
            _git(["-C", str(staging), "fetch", "--depth", "1", "--no-tags",
                  "origin", entry["ref"]])
        _git(["-C", str(staging), "checkout", "-q", "--detach", "FETCH_HEAD"])
        actual = _git(["-C", str(staging), "rev-parse", "HEAD"])
        if actual != entry["sha"]:
            raise DependencyError(
                f"SHA inesperada para {entry['id']}: esperado {entry['sha']}, obtido {actual}"
            )
        info = {
            "name": entry["id"], "upstream": origin,
            "ref": entry["ref"], "sha": actual, "licenseReported": entry["license"],
            "licenseReviewRequired": entry["licenseReview"],
            "note": "Fonte baixada e verificada, não compilada nem incorporada ao AutoMake."
        }
        (staging / "AUTOMAKE_SOURCE_INFO.json").write_text(
            json.dumps(info, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
        )
        if strip_git:
            _remove_tree(staging / ".git")
        staging.rename(target)
        return info
    finally:
        if staging.exists():
            _remove_tree(staging)


def main(argv=None):
    parser = argparse.ArgumentParser(description="Gerenciar downloads de fontes livres por SHA")
    parser.add_argument("command", choices=["list", "validate", "download"])
    parser.add_argument("--catalog", type=Path, default=DEFAULT_CATALOG)
    parser.add_argument("--group", choices=sorted(GROUPS))
    parser.add_argument("--name", help="ID registrado no catálogo")
    parser.add_argument("--destination", type=Path, default=ROOT / "external")
    parser.add_argument("--include-heavy", action="store_true",
                        help="Permitir clone de ferramenta pesada (ex. Blender)")
    parser.add_argument("--strip-git", action="store_true",
                        help="Excluir histórico Git após verificar SHA, para artefatos de fontes")
    args = parser.parse_args(argv)
    try:
        catalog = load_catalog(args.catalog)
        if args.command == "validate":
            print(f"Catálogo válido: {len(catalog['dependencies'])} fontes pinadas")
            return 0
        selected = select_sources(catalog, args.group, args.name, args.include_heavy)
        if args.command == "list":
            for d in selected:
                review = " LICENCA-A-REVISAR" if d["licenseReview"] else ""
                manual = " MANUAL/PESADO" if not d["download"] else ""
                print(f"{d['id']:17} {d['group']:9} {d['ref']:12} {d['sha'][:12]}  {d['license']}{review}{manual}")
            return 0
        for d in selected:
            print(f"Obtendo {d['id']} ({d['repository']}@{d['sha'][:12]})", flush=True)
            item = download_source(d, args.destination, args.strip_git)
            print(f"Verificado: {item['name']} SHA={item['sha']}", flush=True)
        return 0
    except (DependencyError, OSError, json.JSONDecodeError) as exc:
        parser.exit(2, f"Erro no catálogo/download: {exc}\n")


if __name__ == "__main__":
    raise SystemExit(main())
