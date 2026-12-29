# Installation

orpheus ships with `install.py` and `uninstall.py` scripts that handle
installing system dependencies, building the app, and placing `orpheus` on your
system.

## 1. Requirements

- [Git](https://git-scm.com/)
- [Python3](https://www.python.org/downloads/)
- **Windows only:** [MSYS2](https://www.msys2.org) (you must run the scripts
  from the **MSYS2 UCRT64** terminal)

## 2. Install

Clone the repository and run `./install.py`:

```sh
git clone https://github.com/smally2401/orpheus.git
cd orpheus
./install.py
```

What `install.py` does

- On Linux: detects `apt`, `dnf` or `pacman` and installs the required
  development libraries (on Fedora/`dnf`, it also builds and installs Lua 5.4
  to `/usr/local` if not already present). If your package manager isn't
  recognized, it lists the required libraries and asks if you want to continue.
  Once build, it installs `orpheus` and its documentation system-wide (prompts
  for `sudo`).
- On Windows (MSYS2 UCRT64): installs the required MinGW-UCRT64 packages
  with pacman, builds and installs `orpheus`, and prints a PowerShell snippet
  to add `%LOCALAPPDATA%\Programs\orpheus\bin` to your user `PATH` so you can
  run `orpheus` from anywhere:

```sh
$dir = "$env:LOCALAPPDATA\Programs\orpheus\bin"
$old = [Environment]::GetEnvironmentVariable("Path", "User")
[Environment]::SetEnvironmentVariable("Path", "$old;$dir", "User")
```

## 3. Run it

Once installed, you can launch orpheus from any folder:

```sh
orpheus                   # opens your library
orpheus song.mp3          # plays a single file
orpheus ~/Music/SomeAlbum # scans and plays a folder
orpheus --config my.lua   # uses a specific config file
```

## Uninstalling

From the cloned repository folder, run:

```sh
./uninstall.py
```

This removes the installed binary and documentation. Your personal config,
playlists and tag cache are left untouched.
