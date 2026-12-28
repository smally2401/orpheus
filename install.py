#!/usr/bin/env python3

import os
import platform
import shutil
import subprocess
import sys
from enum import Enum


class Color(Enum):
    RED = "\033[31m"
    GREEN = "\033[32m"
    YELLOW = "\033[33m"
    RESET = "\033[0m"


class PkgManager(Enum):
    APT = 1
    DNF = 2
    PACMAN = 3


def install_error(err: str) -> None:
    sys.exit(f"{Color.RED.value}{err}{Color.RESET.value}")


def run_make(sudo: bool) -> None:
    if sudo:
        cmd = ["sudo", "make", "install"]
    else:
        cmd = ["make", "install"]

    try:
        subprocess.run(cmd, check=True)
    except FileNotFoundError:
        install_error("make not found")
    except subprocess.CalledProcessError as e:
        install_error(f"Error: app installation failed (exit code {e.returncode})")
    except OSError as e:
        install_error(f"Error executing make: {e}")


def lin_install_deps(pkg_manager: PkgManager) -> None:
    apt_cmd = [
        "sudo",
        "apt",
        "install",
        "build-essential",
        "pkg-config",
        "libsdl3-dev",
        "libsdl3-image-dev",
        "libglib2.0-dev",
        "liblua5.4-dev",
        "libfontconfig-dev",
    ]

    dnf_cmd = [
        "sudo",
        "dnf",
        "install",
        "gcc",
        "make",
        "pkgconf-pkg-config",
        "SDL3-devel",
        "SDL_image",
        "glib2-devel",
        "lua-devel",
        "fontconfig-devel",
    ]

    pacman_cmd = [
        "sudo",
        "pacman",
        "-S",
        "--needed",
        "base-devel",
        "sdl3",
        "sdl3_image",
        "glib2",
        "lua54",
        "fontconfig",
    ]

    match pkg_manager:
        case PkgManager.APT:
            cmd = apt_cmd
        case PkgManager.DNF:
            cmd = dnf_cmd
        case PkgManager.PACMAN:
            cmd = pacman_cmd

    try:
        subprocess.run(cmd, check=True)
    except FileNotFoundError:
        install_error("Package manager not found")
    except subprocess.CalledProcessError as e:
        install_error(f"Error: package installation failed (exit code {e.returncode})")
    except OSError as e:
        install_error(f"Error executing package manager: {e}")


def continue_prompt() -> None:
    print(
        f"{Color.YELLOW.value}"
        "Warning: unsupported package manager\n\n"
        "The following libraries will be required for installation:\n"
        "make\n"
        "gcc\n"
        "pkg-config\n"
        "SDL3\n"
        "SDL3_image\n"
        "GLib 2\n"
        "Lua 5.4\n"
        "fontconfig\n"
        f"{Color.RESET.value}"
    )

    while True:
        answer = input("Continue to installation anyways? (y/n): ").upper()
        if answer == "Y":
            break
        elif answer == "N":
            install_error("Cancelled installation")
        else:
            print("Please enter y or n")


def match_pkg_manager() -> None:
    pkg_manager: PkgManager | None = None

    if shutil.which("apt"):
        pkg_manager = PkgManager.APT
    elif shutil.which("dnf"):
        pkg_manager = PkgManager.DNF
    elif shutil.which("pacman"):
        pkg_manager = PkgManager.PACMAN
    else:
        continue_prompt()

    if pkg_manager:
        lin_install_deps(pkg_manager)


def linux_install() -> None:
    match_pkg_manager()
    run_make(True)
    print(f"{Color.GREEN.value}Installation finished successfully!{Color.RESET.value}")


def check_msystem() -> None:
    msystem: str | None = os.environ.get("MSYSTEM")
    if msystem != "UCRT64":
        install_error("Script must be run from MSYS2 UCRT64")


def win_install_deps() -> None:
    windows_deps: list[str] = [
        "git",
        "make",
        "mingw-w64-ucrt-x86_64-gcc",
        "mingw-w64-ucrt-x86_64-pkgconf",
        "mingw-w64-ucrt-x86_64-sdl3",
        "mingw-w64-ucrt-x86_64-sdl3-image",
        "mingw-w64-ucrt-x86_64-glib2",
        "mingw-w64-ucrt-x86_64-lua54",
        "mingw-w64-ucrt-x86_64-fontconfig",
    ]

    try:
        subprocess.run(
            ["pacman", "-S", "--needed", "--noconfirm", *windows_deps],
            check=True,
        )
    except FileNotFoundError:
        install_error("pacman not found")
    except subprocess.CalledProcessError as e:
        install_error(f"Error: package installation failed (exit code {e.returncode})")
    except OSError as e:
        install_error(f"Error executing pacman: {e}")


def windows_install() -> None:
    check_msystem()
    win_install_deps()
    run_make(False)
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
    system: str = platform.system()
    if system == "Linux":
        linux_install()
    elif system == "Windows" or "MINGW64_NT" in system:
        windows_install()
    else:
        install_error(f"Platform {system} not supported")


if __name__ == "__main__":
    main()
