# orpheus

A small, scriptable music player written in C with SDL3, miniaudio and Lua.

The C core plays audio, reads tags and draws basic shapes. Everything you
see (the layout, widgets, playlists, keybindings) is written in Lua, so it
can be changed from a config file.

Supported formats: **MP3, FLAC, Ogg Vorbis, Wav**

## Installation

### 1. Install requirements

Install [Git](https://git-scm.com/) to easily clone the repository. The wrapper
install script uses [Python3](https://www.python.org/downloads/). On Windows it is
required to run the script from a [MSYS2](https://www.msys2.org) UCRT64 terminal.

### 2. Run the install script

The script will handle installing dependencies and building the project for you.

```sh
git clone https://github.com/smally2401/orpheus.git
cd orpheus
./install.py
```

## API Documentation

The installer will automatically install the orpheus API documentation on your
device. You can also generate and open it by running:

```sh
mdbook build docs && xdg-open docs/book/index.html
```

## Doxygen Documentation

To generate and open Doxygen docs for the C code, run:

```sh
doxygen Doxyfile && xdg-open html/index.html
```

## License

MIT, see [LICENSE](LICENSE). Bundled libraries: miniaudio, stb_truetype and
stb_vorbis (public domain / MIT-0).
