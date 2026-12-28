#!/usr/bin/env python3

import platform
import subprocess

from install import Color, install_error


def run_make(sudo: bool) -> None:
    if sudo:
        cmd = ["sudo", "make", "uninstall"]
    else:
        cmd = ["make", "uninstall"]

    try:
        subprocess.run(cmd, check=True)
    except FileNotFoundError:
        install_error("make not found")
    except subprocess.CalledProcessError as e:
        install_error(f"Error: app uninstallation failed (exit code {e.returncode})")
    except OSError as e:
        install_error(f"Error executing make: {e}")


def main() -> None:
    system: str = platform.system()
    if system == "Linux":
        run_make(True)
    elif system == "Windows" or "MINGW64_NT" in system:
        run_make(False)
    else:
        install_error(f"Platform {system} not supported")

    print(
        f"{Color.GREEN.value}Uninstallation finished successfully!{Color.RESET.value}"
    )


if __name__ == "__main__":
    main()
