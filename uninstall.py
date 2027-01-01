#!/usr/bin/env python3

import platform
import subprocess

from install import Color, script_error


def run_make() -> None:
    cmd = ["make", "uninstall"]

    try:
        subprocess.run(cmd, check=True)
    except FileNotFoundError:
        script_error("make not found")
    except subprocess.CalledProcessError as e:
        script_error(f"Error: app uninstallation failed (exit code {e.returncode})")
    except OSError as e:
        script_error(f"Error executing make: {e}")


def main() -> None:
    system: str = platform.system()
    if system in ("Linux", "Windows") or "MINGW64_NT" in system:
        run_make()
    else:
        script_error(f"Platform {system} not supported")

    print(
        f"{Color.GREEN.value}Uninstallation finished successfully!{Color.RESET.value}"
    )


if __name__ == "__main__":
    main()
