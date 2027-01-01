#!/usr/bin/env python3

import os
import platform
import shutil
import stat
import subprocess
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

MDBOOK_VERSION = "v0.5.4"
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


def get_mdbook(tmp: Path, system: str) -> Path:
    existing = shutil.which("mdbook")
    if existing:
        return Path(existing)

    if system == "Linux":
        asset = f"mdbook-{MDBOOK_VERSION}-x86_64-unknown-linux-musl.tar.gz"
        archive = tmp / asset
        url = f"https://github.com/rust-lang/mdBook/releases/download/{MDBOOK_VERSION}/{asset}"
        download(url, archive)
        with tarfile.open(archive, "r:gz") as tar:
            tar.extractall(path=tmp, filter="data")
        binary = tmp / "mdbook"
        binary.chmod(binary.stat().st_mode | stat.S_IXUSR)
        return binary

    if system == "Windows":
        asset = f"mdbook-{MDBOOK_VERSION}-x86_64-pc-windows-msvc.zip"
        archive = tmp / asset
        url = f"https://github.com/rust-lang/mdBook/releases/download/{MDBOOK_VERSION}/{asset}"
        download(url, archive)
        with zipfile.ZipFile(archive) as zf:
            zf.extractall(tmp)
        return tmp / "mdbook.exe"

    script_error(f"Unsupported platform: {system}")
    return Path()


def build_docs(tmp: Path, system: str) -> Path:
    mdbook = get_mdbook(tmp, system)
    try:
        subprocess.run([str(mdbook), "build", "docs"], check=True)
    except subprocess.CalledProcessError as e:
        script_error(f"mdbook build failed (exit code {e.returncode})")
    return Path("docs/book")


def install_linux(tmp: Path) -> None:
    bin_path = tmp / "orpheus"
    download(orpheus_url(f"orpheus-{RELEASE_FILE}-linux-amd64"), bin_path)
    bin_path.chmod(bin_path.stat().st_mode | stat.S_IXUSR)

    book_dir = build_docs(tmp, "Linux")

    dest_bin = PREFIX / "bin" / "orpheus"
    dest_doc = PREFIX / "share" / "doc" / "orpheus"
    dest_examples = dest_doc / "examples"
    dest_book = dest_doc / "book"

    try:
        subprocess.run(["install", "-Dm755", str(bin_path), str(dest_bin)], check=True)
        subprocess.run(
            ["install", "-d", str(dest_examples), str(dest_book)], check=True
        )
        subprocess.run(["install", "-m644", "LICENSE", str(dest_doc)], check=True)
        for lua_file in sorted(Path("examples").glob("*.lua")):
            subprocess.run(
                ["install", "-m644", str(lua_file), str(dest_examples)], check=True
            )
        subprocess.run(["cp", "-a", f"{book_dir}/.", str(dest_book)], check=True)
    except subprocess.CalledProcessError as e:
        script_error(f"Install failed (exit code {e.returncode})")

    print(f"\n{Color.GREEN.value}orpheus binary installed in {dest_bin}")
    print(f"orpheus documentation installed in {dest_doc}{Color.RESET.value}")


def install_windows(tmp: Path) -> None:
    archive = tmp / f"orpheus-{RELEASE_FILE}-windows-amd64.zip"
    download(orpheus_url(archive.name), archive)

    book_dir = build_docs(tmp, "Windows")

    local_app_data = os.environ.get("LOCALAPPDATA")
    if not local_app_data:
        script_error("LOCALAPPDATA environment variable not set")

    app_dir = Path(local_app_data) / "Programs" / "orpheus"
    app_dir.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(archive) as zf:
        zf.extractall(app_dir)

    shutil.copy2("LICENSE", app_dir / "LICENSE")
    shutil.copytree("examples", app_dir / "examples", dirs_exist_ok=True)
    shutil.copytree(book_dir, app_dir / "book", dirs_exist_ok=True)

    print(
        f"{Color.GREEN.value}"
        "Installation finished successfully! "
        "To run orpheus from anywhere, add it to your PowerShell path:"
        f"{Color.RESET.value}"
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


if __name__ == "__main__":
    main()
