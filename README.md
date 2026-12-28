# orpheus

A small, scriptable music player written in C with SDL3, miniaudio and Lua.

The C core plays audio, reads tags and draws basic shapes. Everything you
see (the layout, widgets, playlists, keybindings) is written in Lua, so it
can be changed from a config file.

Supported formats: **MP3, FLAC, Ogg Vorbis, Wav**

## Installation

- [Installing on Linux](#installing-on-linux)
- [Building on Windows](#building-on-windows)

## Table of Contents

- [The Config File](#the-config-file)
- [Settings](#settings)
- [Colors and Theme](#colors-and-theme)
- [Default Widgets](#default-widgets)
    - [Geometry](#geometry)
- [Creating Widgets](#creating-widgets)
    - [Class Fields](#class-fields)
    - [Custom Widget Classes](#custom-widget-classes)
    - [Overlays](#overlays)
    - [Keybindings](#keybindings)
- [Playlists and Sorting](#playlists-and-sorting)
- [Library and Tracks](#library-and-tracks)
- [Player and App State](#player-and-app-state)
    - [Events](#events)
    - [Timers](#timers)
- [Talking to the Outside World](#talking-to-the-outside-world)
- [Drawing API](#drawing-api)
- [Replacing the Runtime](#replacing-the-runtime)
- [Architecture](#architecture)
- [License](#license)

## Installing on Linux

### 1. Install the Dependencies

You need a C compiler, `make`, `pkg-config` and these libraries:
SDL3, SDL3_image, GLib/GIO, Lua 5.4 and fontconfig.

**Debian / Ubuntu** (Debian 13+, Ubuntu 25.04+):

```sh
sudo apt install build-essential pkg-config libsdl3-dev libsdl3-image-dev \
                 libglib2.0-dev liblua5.4-dev libfontconfig-dev
```

**Arch Linux**:

```sh
sudo pacman -S base-devel sdl3 sdl3_image glib2 lua54 fontconfig
```

**Fedora**:

```sh
sudo dnf install gcc make pkgconf-pkg-config SDL3-devel SDL_image-devel \
                 glib2-devel lua-devel fontconfig-devel
```

### 2. Build

```sh
git clone https://github.com/smally2401/orpheus.git
cd orpheus
sudo make install
```

This produces the `orpheus` executable in `/usr/local/bin/orpheus`.

### 3. Run

```sh
orpheus                    # opens your library (~/Music)
orpheus song.mp3           # plays a file
orpheus ~/Music/SomeAlbum  # plays a folder
```

## Building on Windows

Windows builds use [MSYS2](https://www.msys2.org), which provides GCC and
prebuild Windows versions of all the libraries orpheus needs.

### 1. Install MSYS2 and the Dependencies

1. Install MSYS2 from https://www.msys2.org
2. Open the **MSYS2 UCRT64** terminal from the start menu
3. Install the build tools and libraries:

```sh
pacman -S --needed git make \
 mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-pkgconf \
 mingw-w64-ucrt-x86_64-sdl3 mingw-w64-ucrt-x86_64-sdl3-image \
 mingw-w64-ucrt-x86_64-glib2 mingw-w64-ucrt-x86_64-lua54 \
 mingw-w64-ucrt-x86_64-fontconfig
```

### 2. Build

In the same UCRT64 terminal:

```sh
git clone https://github.com/smally2401/orpheus.git
cd orpheus
make
./orpheus.exe
```

### 3. Make a Folder

`orpheus.exe` only runs inside the MSYS2 terminal until you copy the DLLs
it needs next to it. To build a self-contained folder:

```sh
mkdir -p dist/licenses
cp orpheus.exe LICENSE dist/
ldd orpheus.exe | awk '/ucrt64/ {print $3}' | xargs -I{} cp {} dist/
cp /ucrt64/bin/gspawn-win64-helper*.exe dist/
for d in $(ldd orpheus.exe | awk '/ucrt64/ {print $3}'); do
  pkg=$(pacman -Qoq "$d")
  cp -r "/ucrt64/share/licenses/${pkg#mingw-w64-ucrt-x86_64-}" dist/licenses/ 2>/dev/null
done
```

## The Config File

orpheus runs `~/.config/orpheus/init.lua` (`$XDG_CONFIG_HOME/orpheus/init.lua`)
at startup. To use a different file, pass `--config FILE`. That directory is
also on Lua's `package.path`, so `require("mything")` loads
`~/.config/orpheus/mything.lua`.

Startup order:

1. The runtime loads (`orpheus.ui`, `orpheus.player`, ...) and saved playlists are read.
2. The default GUI is built.
3. **Your `init.lua` runs**, so it can restyle, move, remove or replace any default widget.
4. The last session is restored and the music directories are scanned.
5. The `ready` event fires.

`examples/` contains a complete config: playlist sidebar, add to playlist and
sort buttons, search, album art and a clock. To try it:

```sh
mkdir -p ~/.config/orpheus && cp examples/*.lua ~/.config/orpheus/
```

Errors in your config are printed to stderr and shown as a red toast. The
default GUI keeps working.

Everything lives in the global table `orpheus`. A config usually starts with:

```lua
local O = orpheus
local ui = O.ui
local theme = O.theme
local player = O.player
```

## Settings

```lua
O.config.music_dirs = { O.paths.music, "/mnt/nas/music" }
O.config.extensions = { "mp3", "flac", "ogg", "oga", "wav" }
O.config.autoscan = true -- rescan music_dirs at startup
O.config.library_sprt = "albumartist,album,disc,track,path" -- or nil
O.config.restore_session = true -- volume, shuffle/repeat, last track + position
O.window.set_fps(60, 10) -- fps while interacting, fps when idle
```

`O.paths` contains `config`, `data` (playlists, session) `cache` (tag
cache), `music` and `home`.

## Colors and Theme

Colors can be `"#rgb"`, `"#rrggbb"`. `"#rrggbbaa"` or `{r, g, b[, a]}` with
values from 0 to 255.

```lua
theme.bg = "#16171d"  -- window background
theme.fg = "#d9dae3"  -- text
theme.dim = "#8b8d9c"  -- secondary text
theme.accent = "#e0a458"  -- slider fill, focus ring, caret
theme.panel = "#1d1e26"  -- lists, inputs, popups
theme.border = "#2e303b"
theme.border_width = 1 -- borders on Lists, Boxes, TextInputs, Images
theme.button, theme.button_hover, theme.button_active
theme.selection -- selected rows
theme.row_alt -- zebra rows (nil to disable)
theme.playing -- text colour of the playing track
theme.error, theme.scrollbar
theme.padding = 6
theme.row_height = nil        -- nil = font height + 6
theme.font = O.gfx.font("Inter", 14)   -- fontconfig name or file path
```

Any widget can override a theme key with its own field, such as `bg`, `fg`,
`border`, `border_width`, `font`, `padding`, `bg_hover`, `bg_active`,
`fill`, `knob`, `selection_bg`, `header_bg` or `header_fg`. Each field can
be a value or a function that returns one:

```lua
ui.get("controls").bg = "#111217"
ui.get("seek").fill = function()
	return player.state() == "paused" and "#666" or theme.accent
end
ui.get("tracklist").border_width = 2
ui.get("tracklist").border = "#e0a458"
```

## Default Widgets

| id                   | class  | what it is                             |
| -------------------- | ------ | -------------------------------------- |
| `now_playing`        | Label  | title / artist / album line at the top |
| `status`             | Label  | "library · N tracks" / scan progress   |
| `tracklist`          | List   | tracks of the current view (`O.view`)  |
| `controls`           | Box    | bottom bar, parent of the next five    |
| `prev` `play` `next` | Button | transport                              |
| `seek`               | Slider | position                               |
| `time`               | Label  | `1:23 / 4:56`                          |
| `volume`             | Slider | volume                                 |

```lua
	ui.get("volume"):remove() -- drop a widget
	ui.get("tracklist").x = 220 -- move it
	ui.get("now_playing").visible = false -- hide it
	ui.get("tracklist").columns[5] = nil -- drop the Time column
	table.insert(ui.get("tracklist").columns, 2, {
		title = "Year",
		width = 50,
		key = "year",
	})
	ui.clear() -- start from an empty window
```

### Geometry

`x`, `y`, `w` and `h` are relative to the parent widget:

| value                    | meaning                                            |
| ------------------------ | -------------------------------------------------- |
| `10`                     | 10 px from the left/top, or 10px wide/tall         |
| `x = -10`                | right edge sits 10 px from the parent's right edge |
| `w = 0`, `w = -10`       | stretch to the parent's right edge (minus 10 px)   |
| `"50%"`, `"100%-56"`     | percentage of the parent size, plus an offset      |
| `function(self, pw, ph)` | anything else                                      |

```lua
-- a bar pinned to the bottom, full width, 56 px tall
ui.Box {
	x = 0,
	y = "100%-56",
	w = 0,
	h = 56,
}
-- a 100 px slider 10 px from the right edge
ui.Slider {
	x = -10,
	y = 18,
	w = 100,
	h = 20,
}
```

Children are clipped to their parent. Later siblings are drawn on top of
earlier ones (`w:raise()` / `w:lower()`).

## Creating Widgets

Built-in classes are `ui.Widget`, `ui.Box`, `ui.Label`, `ui.Button`,
`ui.Slider`, `ui.TextInput`, `ui.List` and `ui.Image`. Create a widget by
calling its class with a table of fields, then attach it:

```lua
	ui.add(ui.Button {
		id = "shuffle_btn",
		x = -10,
		y = 6,
		w = 80,
		h = 28,
		text = function()
			return player.shuffle and "Shuffle ✓" or "Shuffle"
		end,
		active = function()
			return player.shuffle
		end,
		action = function()
			player.set_shuffle(not player.shuffle)
		end,
	})

	ui.get("controls"):add(ui.Label {
		x = -320,
		y = 12,
		w = 60,
		h = 32,
		text = function()
			return os.date("%H:%M")
		end,
	})
```

`ui.add(w[, parent])`, `parent:add(child[, index])`, `w:remove()`,
`ui.get(id)`, `w:find(id)`, `w:raise()`, `w:lower()`.

### Class Fields

- **all widgets**: `id`, `x y w h`, `visible`, `bg`, `border`,
  `border_width`, `clip` (default true), `cursor` (`"hand"`, `"text"`,
  `"arrow"`, ...), `focusable`, `pass_through` (ignore the mouse),
  `children`.
- **Label**: `text`, `fg`, `font`, `align` (`left|center|right`), `padding`.
- **Button**: `text` or `icon` (a function; `ui.icons.play/pause/next/prev/stop`
  are provided), `action(self, button)`, `active` (draws it pressed).
- **Slider**: `value` (0..1, usually a function), `on_change(self, v, final)`,
  `step` (mouse-wheel step), `fill`, `knob`, `track_height`. While the
  user drags, `self.drag_value` is set.
- **TextInput**: `text`, `placeholder`, `on_change(self, text)`,
  `on_submit(self, text)`, `on_cancel(self)`, and the `:set_text(t)` method.
- **List**: `items` (an array or a function returning one), `columns`
  (`{ title=, key= | get=function(item, i), width= px | fraction <= 1 | nil (shares the rest), align= }`),
  `header`, `filter` (`function(item) -> bool`), `row_height`,
  `row_fg(self, item, i)`, `empty_text`, `on_activate(self, item, i)`
  (double-click or Enter), `on_select(self, item, i)`,
  `on_header_click(self, column)`, `on_item_menu(self, item, i, x, y)`
  (right-click). Methods: `:selected_items()`, `:rows()`,
  `:scroll_to(i)`, `:refresh()`. Fields: `selection` (a set) and `scroll`.
  The list supports ctrl- and shift-click selection and keyboard
  navigation.
- **Image**: `image` (an image or a function returning one), `fit`
  (`contain|cover|stretch`), `alpha`, `placeholder(self, x, y, w, h)`.

### Custom Widget Classes

Derive a class with `:extend` and draw in `render` (or override `draw` to
replace the background too). Coordinates passed to draw functions are
absolute. Mouse callbacks receive coordinates relative to the widget.

```lua
local Spectrum = ui.Widget:extend {
	bars = 32,
	render = function(self, x, y, w, h)
		local bw = w / self.bars
		for i = 0, self.bars - 1 do
			local v = (math.sin(O.time() * 3 + i) + 1) / 2
			O.gfx.rect(x + i * bw, y + h * (1 - v), bw - 1, h * v, theme.accent)
		end
	end,
	on_click = function(self, lx, ly, button)
		player.toggle()
	end,
}
ui.add(Spectrum {
	x = 10,
	y = 40,
	w = 300,
	h = 80,
})
```

Widget callbacks:

| callback                        | arguments                                                  |
| ------------------------------- | ---------------------------------------------------------- |
| `on_click`                      | `(lx, ly, button, clicks)`                                 |
| `on_right_click`                | `(lx, ly)`                                                 |
| `on_mouse_down` / `on_mouse_up` | `(lx, ly, button[, clicks])`                               |
| `on_drag`                       | `(lx, ly)`, mouse held after pressing this widget          |
| `on_mouse_move`                 | `(lx, ly)`                                                 |
| `on_enter` / `on_leave`         | `()`                                                       |
| `on_wheel`                      | `(dy, dx)`                                                 |
| `on_key`                        | `(key, mods, combo, repeat)`, only while focused           |
| `on_text`                       | `(text)`, typed text while focused and `wants_text = true` |
| `on_focus` / `on_blur`          | `()`                                                       |
| `update`                        | `(w, h)`, every frame before drawing                       |
| `draw_over`                     | `(x, y, w, h)`, after the children are drawn               |

Events bubble from the deepest widget under the mouse up through its
parents until a widget handles them. A handler that returns `false` lets
the event keep bubbling.

### Overlays

```lua
ui.popup({
	{
		text = "Play",
		action = fn,
	},
	"-",
	{
		text = "Delete",
		action = fn2,
		disabled = false,
		checked = true,
	},
}, x, y)
ui.prompt("Playlist name", "default", function(text)
	-- ...
end)
ui.notify("Saved!", 3) -- toast; (text, seconds, color)
ui.open(widget) / ui.close(widget) -- your own overlays (modal unless modal = false)
```

### Keybindings

Key names are SDL's, lowercased(`space`, `return`, `left`, `f11`, `a`,
`=`). Modifiers are always written in the order `ctrl+alt+shift+super`.

```lua
ui.bind("ctrl+f", function()
	ui.set_focus(ui.get("search"))
end)
ui.bind("n", function()
	player.next()
end)
ui.unbind("space")
```

The defaults are: `space` play/pause, `left`/`right` seek +/-5 s,
`ctrl+left`/`ctrl+right` previous/next, `-`/`=` volume, `ctrl+q` quit.
The focused widget sees keys first. While a text input has focus, plain
keys are typed instead of triggering bindings. Ctrl and alt combos still
reach your bindings

## Playlists and Sorting

`O.playlist` (alias `P` below) manages named playlists. They are stored as
M3U files in `~/.local/share/orpheus/playlists/` and saved automatically
after every change. The library itself is the playlist `O.library.all`.
`O.view` is the playlist the main list is showing, change it with
`O.show(pl)`.

```lua
local P = O.playlist
local fav = P.create("Favorites")-- or P.get("Favorites")
fav:add(ui.get("tracklist"):selected_items(), nil, { unique = true })
fav:remove(track_or_index_or_list)
fav:move(from, to)
fav:clear() fav:shuffle() fav:len() fav:index_of(t)
P.rename("Favorites", "Loved") P.delete("Loved") P.all()
O.show(fav)
```

Sort specs are comma-separated keys, where `-` means descending. Sorting is
stable, case-insensitive and compares numbers numerically:

```lua
O.view:sort("albumartist,year,album,disc,track")
O.view:sort("-year")
O.view:sort(function(a, b)
	return a.duration < b.duration
end)
P.sort_keys.length = function(t)
	return t.duration or 0
end
O.view:sort("-length")
```

Sort keys are the track fields below, plus `albumartist` (fall backs to
`artist`) and `random`.

A sort button is a regular widget:

```lua
ui.add(ui.Button {
	x = 10,
	y = 6,
	w = 70,
	h = 28,
	text = "By year",
	action = function()
		O.view:sort("-year,album,track")
	end
})
```

## Library and Tracks

```lua
O.library.tracks -- every track in the library
O.library.scan(path_or_list, done_fn) -- add files/dirs (incremental, non-blocking)
O.library.rescan() -- prune missing files, rescan music_dirs
O.library.get(path) -- Track for a file (reads tags)
O.library.search("words") -- tracks matching every word
O.library.matcher("words") -- predicate, e.g. for List.filter
```

Track fields: `path`, `filename`, `dir`, `ext`, `title`, `artist`, `album`,
`albumartist`, `genre`, `date`, `year`, `track`, `disc`, `duration`, and
`tags` (every raw tag, lowercase keys, e.g. `t.tags["musicbrainz_trackid"]`).
`t:display()` returns "Artist — Title".

`O.tags(path)` returns the raw tag table for any file.

## Player and App State

```lua
player.play() -- resume
player.play(playlist, index) -- play a playlist from index
player.play(track)
player.pause() player.toggle() player.stop() player.next() player.prev()
player.seek(seconds) player.seek_by(delta)
player.volume([0..1]) -- get / set
player.set_shuffle(bool) player.cycle_repeat() -- repeat_mode: off | all | one
player.state() -- "playing" | "paused" | "stopped"
player.position() player.duration()
player.current player.queue player.index player.shuffle player.repeat_mode

player.now() -- snapshot for scripts:
-- { track, path, title, artist, album, albumartist, tracknumber,
--   duration, position, state, started_at (unix time), queue, index }
```

Poll the state from a timer, or react to events:

```lua
O.every(5, function()
	local now = player.now()
	if now then
		O.util.write_file("/tmp/np.txt", now.artist .. " - " .. now.title)
	end
end)
```

### Events

`O.on(name, fn)` registers a handler and returns it, and `O.off(name, fn)`
removes it. A handler that returns `true` stops other handlers from running.
`O.emit(name, ...)` fires your own events.

| event                                        | arguments                                                         |
| -------------------------------------------- | ----------------------------------------------------------------- |
| `ready`                                      | after startup                                                     |
| `quit`                                       | on exit (playlists, the tag cache and the session are saved here) |
| `update` / `draw`                            | `(dt)` / `()`, every frame                                        |
| `track_changed`                              | `(track, queue, index)`                                           |
| `state_changed`                              | `(state)`                                                         |
| `track_end`                                  | `()`, the track played to the end (the player advances on it)     |
| `queue_finished`                             | `(queue)`                                                         |
| `seeked` / `volume_changed` / `mode_changed` |                                                                   |
| `playlist_changed`                           | `(playlist)`                                                      |
| `playlists_changed` / `view_changed`         | `()` / `(playlist)`                                               |
| `library_progress` / `library_scanned`       | `(done, total)` / `(count)`                                       |
| `mouse_down` / `mouse_up`                    | `(x, y, button, clicks)`                                          |
| `mouse_move` / `wheel`                       | `(x, y)` / `(dx, dy, x, y)`                                       |
| `key_down` / `key_up`                        | `(key, mods, repeat)`                                             |
| `text_input` / `drop`                        | `(text)` / `(path)`                                               |
| `resize` / `focus`                           | `(w, h)` / `(gained)`                                             |
| `error`                                      | `(message)`                                                       |

### Timers

```lua
local t = O.every(1, fn) O.after(0.5, fn) O.cancel(t)
O.time() -- monotonic seconds
O.unix_time()
```

## Talking to the Outside World

Use `O.spawn` to run programs asynchronously. The UI never blocks, and the
callback receives stdout, stderr and the exit status. Combined with curl,
this covers HTTP. `O.checksum` provides the md5 that the last.fm API
signatures need.

```lua
O.spawn({ "curl", "-s", "https://example.org" }, function(out, err, status) ... end)
O.spawn({ "sh", "-c", "cat > /tmp/x" }, { stdin = "data", cwd = "/tmp" }, cb)
O.shell("notify-send 'orpheus' 'hello'")
O.checksum(str[, "md5"|"sha1"|"sha256"|"sha512"])
```

Other helpers:

- `O.fs.scan(dir, exts)`, `O.fs.list(dir)`, `O.fs.stat(path)` (returns
  `{size, mtime, dir}`) and `O.fs.mkdir(path)`.
- `O.util` provides `format_time`, `split`, `trim`, `basename`, `dirname`,
  `extension`, `exists`, `read_file`, `write_file`, `url_encode` and
  `shell_quote`.
- `O.util.save(path, table)` and `O.util.load(path)` persist plain Lua data.

## Drawing API

These functions are only meaningful inside `render` / `draw` / a `draw`
event handler:

```text
local g = O.gfx
g.rect(x, y, w, h, color) g.outline(x, y, w, h, color[, thickness])
g.line(x1, y1, x2, y2, color) g.poly({x1,y1, x2,y2, x3,y3, ...}, color)  -- convex
g.text(str, x, y, color[, font]) -> width
g.measure(str[, font]) -> w, h
g.fit(str, max_w[, font]) -> str truncated with "…"
g.line_height([font])
g.clip(x, y, w, h)  g.unclip() -- nested clip rectangles
g.font(spec, size) -> font | nil, err (font:height(), :measure(s), :fit(s, w))
g.default_font([font]) -- get / set the global default
g.image(path) -> image | nil, err  (PNG, JPEG, ... ; image:size())
g.cover(audio_path) -> embedded album art or nil
g.draw(image, x, y[, w, h[, alpha]])
ui.draw_text(text, x, y, w, h, colour, font, align, padding) -- fitted + aligned
```

Glyphs that the chosen font lacks (CJK, symbols) come from a fallback
font that fontconfig picks automatically.

Window: `O.window.size()`, `set_size(w, h)`, `set_min_size(w, h)`,
`set_title(s)`, `fullscreen([bool])`, `set_fps(active[, idle])`,
`mouse()`, `clipboard([text])`, `cursor(name)`, `screenshot(path.bmp)`.
`O.quit([code])` exits.

## Replacing the Runtime

The runtime modules (`orpheus.core`, `orpheus.ui`, `orpheus.library`,
`orpheus.playlist`, `orpheus.player`, `orpheus.default`) are compiled into
the binary. A file at `~/.config/orpheus/orpheus/<name>.lua` takes
precedence over the built-in module, so you can drop in a completely
different default GUI as `orpheus/default.lua`. When hacking on the
runtime, `--runtime runtime/` loads it from the source tree without
rebuilding.

## Architecture

See [ARCHITECTURE.md](ARCHITECTURE.md) for how the pieces fit together.

## License

MIT, see [LICENSE](LICENSE). Bundled libraries: miniaudio, stb_truetype and
stb_vorbis (public domain / MIT-0).
