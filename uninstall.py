#!/usr/bin/env python3

import os
import platform
import shutil
import sys
from enum import Enum
from pathlib import Path
from typing import NoReturn


class Color(Enum):
    RED = "\033[31m"
    GREEN = "\033[32m"
    YELLOW = "\033[33m"
    RESET = "\033[0m"


def script_error(err: str) -> NoReturn:
    sys.exit(f"{Color.RED.value}{err}{Color.RESET.value}")


def uninstall_linux() -> None:
    prefix = Path.home() / ".local"
    bin_path = prefix / "bin" / "orpheus"
    doc_dir = prefix / "share" / "doc" / "orpheus"

    bin_path.unlink(missing_ok=True)
    if doc_dir.exists():
        shutil.rmtree(doc_dir)


def uninstall_windows() -> None:
    local_app_data = os.environ.get("LOCALAPPDATA")
    if not local_app_data:
        script_error("LOCALAPPDATA environment variable not set")

    app_dir = Path(local_app_data) / "Programs" / "orpheus"
    if app_dir.exists():
        shutil.rmtree(app_dir)


def main() -> None:
    system = platform.system()
    if system == "Linux":
        uninstall_linux()
    elif system == "Windows":
        uninstall_windows()
    else:
        script_error(f"Platform {system} not supported")

    print(
        f"{Color.GREEN.value}Uninstallation finished successfully!{Color.RESET.value}"
    )


if __name__ == "__main__":
    main()
