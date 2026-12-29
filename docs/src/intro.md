# Introduction

Welcome to **orpheus**, a small, fast, scriptable music player written in C
with SDL3, miniaudio, and Lua 5.4.

The idea behind orpheus is simple: the C code handles the heavy lifting
(decoding audio, reading tags, loading fonts, and drawing primitives), while
**everything you actually see and interact with lives in Lua**.

Out of the box, you get a clean, keyboard-friendly player that scans yoir
library, caches tags, and remembers where you left off. Whenever you want to
make it yours, your `~/.config/orpheus/init.lua` can restyle colors, move or
hide built-in widgets, add new buttons or sidebars, rebind keys, or even
replace the default interface completely.

## What a config looks like

Configuring orpheus doesn't require learning a custom config language, it's
just plain Lua:

```lua
local O = orpheus

O.config.music_dirs = { O.paths.music, "/mnt/nas/music" }
O.theme.accent = "#e0a458"
O.ui.bind("n", function()
	O.player.next()
end)
```

## Supported formats

- Audio playback & tags: MP3, FLAC, Ogg Vorbis, WAV
- Tags only: Opus (metadata and duration are read, playback is not yet supported)
- Images & cover art: PNG, JPEG, and embedded ID2v2 / FLAC / Vorbis pictures

## Where to go next

- Just getting started? Head to [Installation](getting-started/installation.md) and [The Config File & Startup Order](getting-started/config.md).
- Want to tweak the look or layout? Check out [Colors & Theme](getting-started/theme.md) and the [User Interface](ui/index.md) section.
- Prefer to learn by example? Jump straight to [Full Config Overview](examples/overview.md) to see a playlist sidebar, live search and album art put together.
- Curious how the C and Lua sides fit together? Read [Architecture](internals/architecture.md).
