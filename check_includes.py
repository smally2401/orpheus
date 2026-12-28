#!/usr/bin/env python3

import subprocess
import sys
from pathlib import Path


def filter_output(output: str) -> str:
    kept = []
    in_block = False

    for line in output.splitlines():
        if "should add these lines:" in line or "should remove these lines:" in line:
            in_block = True
        elif "The full include-list for" in line or line == "---":
            in_block = False
            continue

        if in_block:
            kept.append(line)

    return "\n".join(kept).rstrip("\n")


def run_iwyu(path: Path) -> str:
    result = subprocess.run(
        ["iwyu_tool", "-p", ".", str(path)],
        stdin=subprocess.DEVNULL,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        errors="replace",
        check=False,
    )

    return result.stdout


def main() -> None:
    src = Path("src")
    if not src.is_dir():
        sys.exit("error: src/ directory not found")

    files = sorted(
        (p for p in src.rglob("*.c") if p.is_file() and not p.is_symlink()),
        key=str,
    )

    for path in files:
        filtered = filter_output(run_iwyu(path))
        if filtered:
            print(f"=== {path}===")
            print(filtered, end="\n\n", flush=True)


if __name__ == "__main__":
    try:
        main()
    except FileNotFoundError as err:
        sys.exit(f"error: {err.filename} not found in PATH")
