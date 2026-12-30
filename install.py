#!/usr/bin/env python3

import os
import platform
import shutil
import subprocess
import sys
import tarfile
import tempfile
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
    env = os.environ.copy()
    pkg_path = env.get("PKG_CONFIG_PATH", "")
    env["PKG_CONFIG_PATH"] = (
        f"/usr/local/lib/pkgconfig:{pkg_path}"
        if pkg_path
        else "/usr/local/lib/pkgconfig"
    )

    cargo_bin = os.path.expanduser("~/.cargo/bin")
    env["PATH"] = f"{cargo_bin}:{env.get('PATH', '')}"

    try:
        subprocess.run(["make"], env=env, check=True)
        if sudo:
            subprocess.run(
                [
                    "sudo",
                    "env",
                    f"PATH={env['PATH']}",
                    f"PKG_CONFIG_PATH={env['PKG_CONFIG_PATH']}",
                    "make",
                    "install",
                ],
                check=True,
            )
        else:
            subprocess.run(["make", "install"], env=env, check=True)
    except FileNotFoundError:
        install_error("make not found")
    except subprocess.CalledProcessError as e:
        install_error(f"Error: app installation failed (exit code {e.returncode})")
    except OSError as e:
        install_error(f"Error executing make: {e}")


def dnf_install_lua() -> None:
    env = os.environ.copy()
    pkg_path = env.get("PKG_CONFIG_PATH", "")
    env["PKG_CONFIG_PATH"] = (
        f"/usr/local/lib/pkgconfig:{pkg_path}"
        if pkg_path
        else "/usr/local/lib/pkgconfig"
    )

    check = subprocess.run(
        ["pkg-config", "--exists", "lua5.4"],
        env=env,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        check=False,
    )
    if check.returncode == 0:
        print(
            f"{Color.GREEN.value}Lua 5.4 already installed, skipping build.{Color.RESET.value}"
        )
        return

    pc_content = """\
V=5.4
R=5.4.8
prefix=/usr/local
INSTALL_BIN=${prefix}/bin
INSTALL_INC=${prefix}/include
INSTALL_LIB=${prefix}/lib
INSTALL_MAN=${prefix}/man/man1

exec_prefix=${prefix}
libdir=${exec_prefix}/lib
includedir=${prefix}/include

Name: Lua
Description: An Extensible Extension Language
Version: ${R}
Requires:
Libs: -L${libdir} -llua -lm -ldl
Cflags: -I${includedir}
"""

    with tempfile.TemporaryDirectory() as tmp:
        tarball = os.path.join(tmp, "lua-5.4.8.tar.gz")
        src_dir = os.path.join(tmp, "lua-5.4.8")
        pc_tmp = os.path.join(tmp, "lua5.4.pc")

        try:
            subprocess.run(
                [
                    "curl",
                    "-L",
                    "-R",
                    "-o",
                    tarball,
                    "https://www.lua.org/ftp/lua-5.4.8.tar.gz",
                ],
                check=True,
            )
        except FileNotFoundError:
            install_error("curl not found")
        except subprocess.CalledProcessError as e:
            install_error(f"Error: Lua download failed (exit code {e.returncode})")
        except OSError as e:
            install_error(f"Error executing curl: {e}")

        with tarfile.open(tarball, "r:gz") as tar:
            tar.extractall(path=tmp, filter="data")

        try:
            subprocess.run(["make", "all", "test"], cwd=src_dir, check=True)
            subprocess.run(
                ["sudo", "make", "install", "INSTALL_TOP=/usr/local"],
                cwd=src_dir,
                check=True,
            )
            with open(pc_tmp, "w", encoding="utf-8") as f:
                f.write(pc_content)
            subprocess.run(
                [
                    "sudo",
                    "install",
                    "-Dm644",
                    pc_tmp,
                    "/usr/local/lib/pkgconfig/lua5.4.pc",
                ],
                check=True,
            )
        except FileNotFoundError:
            install_error("make not found")
        except subprocess.CalledProcessError as e:
            install_error(f"Error: Lua build failed (exit code {e.returncode})")
        except OSError as e:
            install_error(f"Error executing make: {e}")


def lin_install_deps(pkg_manager: PkgManager) -> None:
    apt_cmd = [
        "sudo",
        "apt",
        "install",
        "-y",
        "build-essential",
        "pkg-config",
        "libsdl3-dev",
        "libsdl3-image-dev",
        "libglib2.0-dev",
        "liblua5.4-dev",
        "libfontconfig-dev",
        "cargo",
    ]

    dnf_cmd = [
        "sudo",
        "dnf",
        "install",
        "-y",
        "gcc",
        "make",
        "pkgconf-pkg-config",
        "SDL3-devel",
        "SDL3_image-devel",
        "glib2-devel",
        "fontconfig-devel",
        "cargo",
    ]

    pacman_cmd = [
        "sudo",
        "pacman",
        "-S",
        "--needed",
        "--noconfirm",
        "base-devel",
        "sdl3",
        "sdl3_image",
        "glib2",
        "lua54",
        "fontconfig",
        "rust",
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
        subprocess.run(["cargo", "install", "mdbook"], check=True)
    except FileNotFoundError:
        install_error("Package manager not found")
    except subprocess.CalledProcessError as e:
        install_error(f"Error: package installation failed (exit code {e.returncode})")
    except OSError as e:
        install_error(f"Error executing package manager: {e}")

    if pkg_manager == PkgManager.DNF:
        dnf_install_lua()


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
        "mingw-w64-ucrt-x86_64-mdbook",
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
