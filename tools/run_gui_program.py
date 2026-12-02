"""Executa e aguarda EXEs Windows (inclusive GUI subsystem) em testes CI.

PowerShell pode retornar antes de programas WIN32_EXECUTABLE terminarem;
subprocess.run aguarda corretamente, sem passar por cmd.exe/shell.
"""
import argparse
import subprocess
import sys


def run(executable, args, timeout=300):
    try:
        result = subprocess.run(
            [executable, *args],
            shell=False,
            timeout=timeout,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            encoding="utf-8",
            errors="replace",
            check=False,
        )
    except subprocess.TimeoutExpired as exc:
        print(f"Tempo máximo excedido ({timeout}s): {exc}", file=sys.stderr)
        # TimeoutExpired may expose bytes even with text encoding configured.
        for label, payload in (("STDOUT", exc.stdout), ("STDERR", exc.stderr)):
            if payload:
                if isinstance(payload, bytes):
                    payload = payload.decode("utf-8", errors="replace")
                print(f"{label} (final antes do timeout):", payload[-12000:], file=sys.stderr, flush=True)
        return 124
    except OSError as exc:
        print(f"Falha ao iniciar processo: {exc}", file=sys.stderr)
        return 125

    if result.stdout:
        print("STDOUT:", result.stdout, flush=True)
    if result.stderr:
        print("STDERR:", result.stderr, file=sys.stderr, flush=True)
    print(f"EXE terminou com código {result.returncode}", flush=True)
    return result.returncode


def main():
    p = argparse.ArgumentParser(description="Executa aplicativo GUI e aguarda resultado")
    p.add_argument("--timeout", type=int, default=300)
    p.add_argument("executable")
    p.add_argument("args", nargs=argparse.REMAINDER)
    opts = p.parse_args()
    return run(opts.executable, opts.args, opts.timeout)


if __name__ == "__main__":
    sys.exit(main())
