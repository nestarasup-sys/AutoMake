"""Avalia gates do plano AutoMake sem confundir código com produto utilizável.

Somente biblioteca padrão; não depende da API GitHub ou de credenciais.
"""
import argparse
import json
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT = ROOT / "planning" / "marcos.json"


class PlanError(ValueError):
    pass


def inspect_plan(path=DEFAULT):
    data = json.loads(Path(path).read_text(encoding="utf-8"))
    if not isinstance(data, dict) or data.get("schemaVersion") != 1:
        raise PlanError("Versão inválida do plano")
    phases = data.get("phases")
    if not isinstance(phases, list) or not phases:
        raise PlanError("Nenhuma fase encontrada")
    ids = set()
    report = []
    for phase in phases:
        if not isinstance(phase, dict) or not phase.get("id") or not isinstance(phase.get("gates"), list):
            raise PlanError("Fase inválida")
        if not phase["gates"]:
            raise PlanError("Fase sem critérios de aceite")
        if phase["id"] in ids:
            raise PlanError("ID duplicado de fase")
        ids.add(phase["id"])
        passed = 0
        pending = []
        for gate in phase["gates"]:
            key = gate.get("id")
            if not isinstance(key, str) or not key or key in ids:
                raise PlanError("Gate sem ID ou ID duplicado: " + str(key))
            ids.add(key)
            if type(gate.get("done")) is not bool:
                raise PlanError("Gate sem estado booleano: " + key)
            if not isinstance(gate.get("title"), str) or not gate["title"]:
                raise PlanError("Gate sem descrição: " + key)
            if gate["done"]:
                ev = gate.get("evidence")
                if not isinstance(ev, str) or not ev.startswith("https://github.com/"):
                    raise PlanError("Gate concluído sem evidência GitHub: " + key)
                passed += 1
            else:
                pending.append({"id": key, "title": gate["title"]})
        report.append({"id": phase["id"], "title": phase["title"],
                       "release": phase.get("release", ""),
                       "done": passed, "total": len(phase["gates"]),
                       "complete": passed == len(phase["gates"]), "pending": pending})
    totals = {"done": sum(p["done"] for p in report),
              "total": sum(p["total"] for p in report)}
    blocker = next(({"phase": p["id"], **p["pending"][0]}
                    for p in report if p["pending"]), None)
    return {"schemaVersion": 1, "target": data.get("target"),
            "totals": totals, "phases": report, "nextBlocker": blocker,
            "releaseReady": all(p["complete"] for p in report)}


def format_report(report):
    lines = ["AutoMake — situação real de entrega",
             f"Critérios com evidência: {report['totals']['done']}/{report['totals']['total']} (não é % de código)"]
    for p in report["phases"]:
        label = "CONCLUÍDO" if p["complete"] else "PENDENTE"
        lines.append(f"{p['id']} {p['title']}: {p['done']}/{p['total']} — {label}")
        if p["pending"]:
            lines.append(f"  Próximo: {p['pending'][0]['title']}")
    lines.append("Release 1.0: " + ("APTA PARA REVISÃO FINAL" if report["releaseReady"] else "BLOQUEADA"))
    return "\n".join(lines)


def main(argv=None):
    parser = argparse.ArgumentParser(description="Gates de entrega reais do AutoMake")
    parser.add_argument("--plan", type=Path, default=DEFAULT)
    parser.add_argument("--json-out", type=Path)
    parser.add_argument("--strict", action="store_true", help="Falhar enquanto houver gates pendentes; usar em release estável")
    parser.add_argument("--github-summary", action="store_true", help="Adicionar tabela simples ao GITHUB_STEP_SUMMARY")
    args = parser.parse_args(argv)
    try:
        report = inspect_plan(args.plan)
    except (OSError, ValueError, KeyError) as exc:
        parser.exit(2, f"Plano inválido: {exc}\n")
    print(format_report(report))
    if args.json_out:
        args.json_out.parent.mkdir(parents=True, exist_ok=True)
        args.json_out.write_text(json.dumps(report, ensure_ascii=False, indent=2)+"\n", encoding="utf-8")
    if args.github_summary and os.environ.get("GITHUB_STEP_SUMMARY"):
        with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as file:
            file.write("## AutoMake — gates de entrega\n\n")
            file.write("| Fase | Confirmados | Estado |\n|---|---:|---|\n")
            for p in report["phases"]:
                file.write(f"| {p['id']} — {p['title']} | {p['done']}/{p['total']} | {'Concluída' if p['complete'] else 'Em aberto'} |\n")
            file.write("\n**Release 1.0:** "+("apta para revisão final" if report["releaseReady"] else "bloqueada")+"\n")
    return 0 if (not args.strict or report["releaseReady"]) else 1


if __name__ == "__main__":
    sys.exit(main())
