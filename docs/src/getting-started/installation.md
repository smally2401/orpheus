# Installation

orpheus provides prebuilt release archives for Linux and Windows (`x86_64`)
along with standalone `install.py` and `uninstall.py` scripts that require no
package manager or cloned repository.

## Quick install

Requires [Python3](https://www.python.org/downloads/). Run the appropiate
command for your platform:

- **Linux:**

```sh
curl -fsSL https://raw.githubusercontent.com/smally2401/orpheus/refs/heads/master/install.py | python3
```

- **Windows:**

```sh
curl -fsSL https://raw.githubusercontent.com/smally2401/orpheus/refs/heads/master/install.py | python
```

You can also download [the python script](https://raw.githubusercontent.com/smally2401/orpheus/refs/heads/master/install.py)
and run the file afterwards.

What `install.py` does:

- **Linux:** downloads the release `.tar.gz`, extracts it into
  `~/.local` (binary in `~/.local/bin/orpheus`, docs and examples in
  `~/.local/share/doc/orpheus`), and marks the binary executable.
- **Windows:** downloads the release `.zip`, extracts it into
  `%LOCALAPPDATA%\Programs\orpheus`, and prints the PowerShell command to add
  its `bin` folder to your user `PATH`.

## Manual install (GitHub Releases)

If you prefer not to run the script:

1. Download the archive for your platform from the
   [Releases](https://github.com/smally2401/orpheus/releases) page.
2. Extract the archive:
    - **Linux:**
        ```sh
        mkdir -p ~/.local
        tar -xzf orpheus-<version>-lomix-amd64.tar.gz -C ~/.local
        chmod +x ~/.local/bin/orpheus
        ```
    - **Windows:** extract the zip contents into
      `%LOCALAPPDATA%\Programs\orpheus`.

## Adding orpheus to your PATH

- **Linux:** ensure `~/.local/bin` is in your `PATH` (for example, add
  `export PATH="$HOME/.local/bin:$PATH"` to your shell profile).
- **Windows (PowerShell):**
    ```sh
    $dir = "$env:LOCALAPPDATA\Programs\orpheus\bin"
    $old = [Environment]::GetEnvironmentVariable("Path", "User")
    [Environment]::SetEnvironmentVariable("Path", "$old;$dir", "User")
    ```

## Run

Once installed, you can launch orpheus from any folder:

```sh
orpheus                   # opens your library
orpheus song.mp3          # plays a single file
orpheus ~/Music/SomeAlbum # scans and plays a folder
orpheus --config my.lua   # uses a specific config file
```

On Windows, replace `orpheus` with `orpheus.exe`.

## Uninstalling

Run the standalone uninstall script:

```sh
curl -fsSL https://raw.githubusercontent.com/smally2401/orpheus/refs/heads/master/uninstall.py | python3
```

This removes the installed binary and documentation while leaving
your personal config, playlists and tag cache untouched.
