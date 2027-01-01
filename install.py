#!/usr/bin/env python3

import os
import platform
import shutil
import stat
import sys
import tarfile
import tempfile
import urllib.error
import urllib.request
import zipfile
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


OWNER = "smally2401"
REPO = "orpheus"
RELEASE_TAG = "v0.2.0-dev"
RELEASE_FILE = "0.2.0-dev"
PREFIX = Path.home() / ".local"


def download(url: str, dest: Path) -> None:
    print(f"Downloading {url}...")
    req = urllib.request.Request(url, headers={"User-Agent": "orpheus-installer"})
    try:
        with urllib.request.urlopen(req) as resp, open(dest, "wb") as f:
            shutil.copyfileobj(resp, f)
    except urllib.error.HTTPError as e:
        script_error(f"Download failed ({e.code}): {url}")
    except urllib.error.URLError as e:
        script_error(f"Network error: {e.reason}")


def orpheus_url(asset_name: str) -> str:
    return f"https://github.com/{OWNER}/{REPO}/releases/download/{RELEASE_TAG}/{asset_name}"


def install_linux(tmp: Path) -> None:
    archive = tmp / f"orpheus-{RELEASE_FILE}-linux-amd64.tar.gz"
    download(orpheus_url(archive.name), archive)

    PREFIX.mkdir(parents=True, exist_ok=True)
    with tarfile.open(archive, "r:gz") as tar:
        tar.extractall(path=PREFIX, filter="data")

    dest_bin = PREFIX / "bin" / "orpheus"
    dest_bin.chmod(dest_bin.stat().st_mode | stat.S_IXUSR)
    dest_doc = PREFIX / "share" / "doc" / "orpheus"

    print(f"\n{Color.GREEN.value}orpheus binary installed in {dest_bin}")
    print(f"orpheus documentation installed in {dest_doc}{Color.RESET.value}")


def install_windows(tmp: Path) -> None:
    archive = tmp / f"orpheus-{RELEASE_FILE}-windows-amd64.zip"
    download(orpheus_url(archive.name), archive)

    local_app_data = os.environ.get("LOCALAPPDATA")
    if not local_app_data:
        script_error("LOCALAPPDATA environment variable not set")

    app_dir = Path(local_app_data) / "Programs" / "orpheus"
    app_dir.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(archive) as zf:
        zf.extractall(app_dir)

    print(
        "Installation finished successfully! "
        "To run orpheus from anywhere, add it to your PowerShell path:"
    )
    print(
        '$dir = "$env:LOCALAPPDATA\\Programs\\orpheus\\bin"\n'
        '$old = [Environment]::GetEnvironmentVariable("Path", "User")\n'
        '[Environment]::SetEnvironmentVariable("Path", "$old;$dir", "User")'
    )


def main() -> None:
    system = platform.system()
    machine = platform.machine().lower()
    if machine not in ("x86_64", "amd64"):
        script_error(f"Unsupported architecture: {machine}")

    with tempfile.TemporaryDirectory() as tmp:
        tmp_path = Path(tmp)
        if system == "Linux":
            install_linux(tmp_path)
        elif system == "Windows":
            install_windows(tmp_path)
        else:
            script_error(f"Unsupported platform: {system}")

    if sys.stdin.isatty():
        input("Press Enter to exit... ")


if __name__ == "__main__":
    main()
