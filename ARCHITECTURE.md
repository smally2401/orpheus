# Architecture

This file covers only what isn't obvious from reading the code.

## Boundary rule

C only provides capabilities that Lua can't provide (well) on its own:
pixels, fonts, audio decoding, binary tag parsing, directory walking,
child processes and hashing. Anything that is policy (what plays next,
how a list looks, what a playlist is) lives in `runtime/`, so a config can
replace it.

Tag parsing is in C even though Lua 5.4's `string.unpack` could do it,
because scanning thousands of files at startup must be fast and must never
throw on malformed input. HTTP isn't built in at all: `orpheus.spawn` plus
curl covers it without a TLS stack in the binary.

## C -> Lua: one entry point

C never calls into Lua directly except through `orpheus._event(name, ...)`
(`script_event`). The `frame` pseudo-event runs timers, then `update`,
then `draw`. Everything else is forwarded to `orpheus.emit`. Because of
that, a Lua error can only escape through `script_pcall`, which logs it.
Inside Lua, `emit` isolates each listener with `xpcall`, so one broken
handler doesn't break the others.

## Main loop and pacing (`main.c`)

- The loop sleeps in `SDL_WaitEventTimeout` until the next frame is due, so
  input wakes it up immediately.
- It runs at `app.fps` (60) for 750 ms after any event and at
  `app.idle_fps` (10) otherwise. That is enough for a progress bar and
  keeps an idle player at a few percent of one core. While the window is
  hidden or occluded, nothing is drawn, but the loop still ticks at 4 Hz
  so timers and track changes keep working.
- Every iteration drains the default GLib main context. This is how
  `GSubprocess` completions for `orpheus.spawn` get delivered, on the main
  thread, so Lua is never re-entered from another thread.
- End-of-track is polled (`audio_poll_finished`) instead of using
  miniaudio's end callback, which runs on the audio thread. The audio
  thread lives entirely inside miniaudio and never touches Lua.

## Embedded runtime

`tools/embed.c` turns `runtime/*.lua` into `build/runtime_embed.c`. An extra
`package.searchers` entry, appended last, resolves `orpheus.<name>`
modules. In order:

1. `~/.config/orpheus/orpheus/<name>.lua`, through the normal Lua
   searcher, because the config dir is prepended to `package.path`
2. `--runtime DIR/<name>.lua`
3. the embedded copy

## Fonts (`font.c`)

- Faces (parsed font files) are cached globally and shared across sizes.
  A `Font` is a face at one pixel size plus a glyph cache.
- Glyphs are rasterised on first use into 1024×1024 RGBA atlas pages
  (white plus coverage in the alpha channel), packed in shelves, and
  tinted with texture colour modulation.
- When a codepoint is missing from the primary face, fontconfig is asked
  for a font that contains that character. The result, including
  "nothing found", is cached per codepoint, so fontconfig is queried at
  most once per character and size.
- `stbtt_GetGlyphKernAdvance` walks the GPOS table on every call, so pair
  kerning goes through a small direct-mapped cache in each `Font`.
- If fontconfig finds no font at all, text falls back to SDL's built-in
  8×8 debug font, so the UI still works.

## Tag reader (`tags.c`)

- Results come back through a key/value callback using Vorbis-comment
  naming, so the C side has no fixed schema. Normalisation (track `"3/12"`
  -> 3, year from date) happens in `library.lua`.
- `duration` comes from headers only: Xing/Info/VBRI frame counts or a CBR
  estimate for MP3, STREAMINFO for FLAC, the last page's granule position
  for Ogg, and the data chunk size for WAV. Nothing is decoded.
- The cover art path reuses the same parser with `want_picture`. Text-only
  reads skip picture frames entirely.
- Every length read from a file is bounds-checked against the buffer, and
  any single read is capped at 64 MiB. It has been run under ASan/UBSan
  against a real library plus truncated and randomly corrupted copies.

## UI model (`runtime/ui.lua`)

- The tree is retained but drawn immediately: each frame lays out and
  draws the whole tree. Layout results (`ax, ay, aw, ah`) and
  `_drawn = ui.frame` are stored on each widget, and hit-testing uses the
  last frame's results, so a widget that wasn't drawn can't be hit.
- Style and data fields may be functions, evaluated on every frame. That's
  why "bind a label to the current song" is just `text = function() ... end`,
  with no observer machinery.
- `List:rows()` caches the filtered rows. The cache is keyed on the source
  table, its length, the filter function and `ui.generation`, which is
  bumped by every playlist change. Filtering therefore runs only when
  something changed, not on every frame.
- Overlays (popups, prompts, toasts) are separate roots drawn after
  `ui.root`. They receive input first, and modal overlays swallow it.

## Data and persistence

| file                                     | written by                                                    | format                                          |
| ---------------------------------------- | ------------------------------------------------------------- | ----------------------------------------------- |
| `$XDG_DATA_HOME/orpheus/playlists/*.m3u` | playlist.lua, debounced 0.5 s after a change, flushed on quit | extended M3U                                    |
| `$XDG_DATA_HOME/orpheus/session.lua`     | player.lua on quit                                            | `return { ... }`                                |
| `$XDG_CACHE_HOME/orpheus/library.lua`    | library.lua after scans and on quit                           | raw tags keyed by path, validated by mtime+size |

Lua data files are written with `util.save` (via a temp file, then rename)
and read with `loadfile` in an empty environment. The tag cache is only
pruned after a full `rescan()`, so opening single files from the command
line doesn't discard the library cache.

Tracks are interned per path (`library.by_path`). Playlists loaded from M3U
contain the same objects as the library, so identity comparisons
(`queue:index_of(player.current)`) work across views. The player
re-resolves its index from `player.current` whenever the queue was
re-sorted under it.

## Memory

All C allocations go through `xmalloc` & co. (exit on failure). GLib
allocations abort on failure by design. Lua uses a custom allocator that
exits instead of raising a memory error.

## Tests

`make check` syntax-checks all Lua, then runs `tests/run.lua` _as a config_
under `SDL_VIDEO_DRIVER=offscreen`, with XDG dirs redirected to
`build/test`. The tests run sequentially inside a coroutine so they can
wait for frames, timers and child processes. Fixtures (WAV with INFO
chunks, ID3v2.3/2.4 files) are generated by the test itself, and UI
interaction is tested by injecting events through `orpheus._event`. If
there is no audio device, the playback tests are skipped.
