# orpheus

A small, scriptable music player written in C with SDL3, miniaudio and Lua.

The C core plays audio, reads tags and draws basic shapes. Everything you
see (the layout, widgets, playlists, keybindings) is written in Lua, so it
can be changed from a config file.

Supported formats: **MP3, FLAC, Ogg Vorbis, Wav**

## Installation

### Quick install (recommended)

Requires [Python3](https://www.python.org/downloads/). Run:

```sh
curl -fsSL https://raw.githubusercontent.com/smally2401/orpheus/refs/heads/master/install.py | python3
```

### Manual install (GitHub Releases)

1. Download the archive for your platform from the
   [Releases](https://github.com/smally2401/orpheus/releases) page.
2. Extract it to:
    - **Linux:** `~/.local/`
    - **Windows:** `%LOCALAPPDATA%\Programs/orpheus\`

On Linux, make sure `~/.local/bin` is in your `PATH`. On Windows, add `%LOCALAPPDATA%
\Programs\orpheus\bin` to your user `PATH`.

## API Documentation

The releases already come with orpheus' documentation. To open it, go inside
the `book` directory and open `index.html` on your browser.

To generate them from source and open them, run inside a cloned repo:

```sh
mdbook build docs && xdg-open docs/book/index.html
```

## Building from source

Clone the repository and run `build.py` (requires [Git](https://git-scm.com/) and
[Python3](https://www.python.org/downloads/), plus [MSYS2](https://www.msys2.org)
UCRT64 on Windows):

```sh
git clone https://github.com/smally2401/orpheus.git
cd orpheus
./build.py
```

## Doxygen Documentation

To generate and open Doxygen docs for the C code, run inside a cloned repo:

```sh
doxygen Doxyfile && xdg-open html/index.html
```

## License

MIT, see [LICENSE](LICENSE). Bundled libraries: miniaudio, stb_truetype and
stb_vorbis (public domain / MIT-0).
