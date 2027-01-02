# Drawing & Window API

`orpheus.gfx` gives you immediate-mode 2D drawing primitives, font loading,
image loading, and embedded album art decoding. `orpheus.window` hamdles
window size, title, fullscreen, FPS limits, clipboard, cursor shapes, and
screenshots.

Drawing calls should only happen inside a widget's `render` / `draw` /
`draw_over` method or a `draw` event listener.

## Quick example

```lua
local O = orpheus
local gfx = O.gfx
local win = O.window

-- Load a custom font and an album cover
local title_font = gfx.font("Inter:bold", 16)
local art = gfx.cover("/path/to/song.mp3")

-- Draw inside a custom widget
local Card = O.ui.Widget:extend {
    render = function(self, x, y, w, h)
        gfx.rect(x, y, w, h, O.theme.panel)
        gfx.outline(x, y, w, h, O.theme.border, 1)
        if art then
            gfx.draw(art, x + 8, y + 8, 48, 48)
        end
        gfx.text("Hello!", x + 64, y + 20, O.theme.fg, title_font)
    end,
}

-- Tweak the window
win.set_title("My Player")
win.set_min_size(640, 400)
```

## orpheus.gfx

### Shapes & clipping

| signature                                    | what it does                                                                                           |
| -------------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| `gfx,rect(x, y, w, h, color)`                | Draws a filled rectangle.                                                                              |
| `gfx.outline(x, y, w, h, color, thickness?)` | Draws a rectangle outline (default `thickness = 1`).                                                   |
| `gfx.line(x1, y1, x2, y2, color)`            | Draws a 1 px line between two points.                                                                  |
| `gfx.poly(points, color)`                    | Draws a filled convex polygon from `{ x1, y1, x2, y2, x3, y3, ... }` (ignored if fewer than 3 points). |
| `gfx.clip(x, y, w, h)`                       | Pushes a clip rectangle intersected with the current clip region (stack limit: 64).                    |
| `gfx.unclip()`                               | Pops the top clip rectangle.                                                                           |

### Text & fonts

Missing glyphs are automatically filled in fron a fallback font via
fontconfig.

| signature                                     | what it does                                                                                            |
| --------------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| `gfx.text(str, x, y, color, font?) -> number` | Draws UTF-8 text at `(x, y)` and returns its rendered width in pixels.                                  |
| `gfx.measure(str, font?) -> w, h`             | Measures the width and height of `str` without drawing it.                                              |
| `gfx.fit(str, max_w, font?) -> string`        | TZruncates `str` with `"…"` so it fits within `max_w` pixels.                                           |
| `gfx.line_height(font?) -> number`            | Returns the line height of `font` (or the default font).                                                |
| `gfx.font(spec, size?) -> Font?, string?`     | Loads a font by fontconfig spec or file path (default `size = 14`). Returns `nil, err` on failure.      |
| `gfx.default_font(font?) -> Font?`            | Gets the global default font (initialized to `"sans-serif"` at 14px), or sets it when `font` is passed. |

Each loaded `Font` object also has these methods:

- `font:height() -> number`: line height in pixels.
- `font:size() -> number`: requested font size in pixels.
- `font:measure(str) -> w, h`: same as `gfx.measure(str, font)`.
- `font:fit(str, max_w) -> string`: same as `gfx.fit(str, max_w, font)`.

### Images & cover art

| signature                                  | what it does                                                                                                               |
| ------------------------------------------ | -------------------------------------------------------------------------------------------------------------------------- |
| `gfx.image(path) -> Image?, string?`       | Loads an image file (PNG, JPEG, etc.) as a texture. returns `nil, err` on failure.                                         |
| `gfx.cover(audio_path) -> Image?, string?` | Extracts embedded album art from an audio file. Returns `nil` if no picture is embedded (or `nil, err` if decoding fails). |
| `gfx.draw(image, x, y, w?, h?, alpha?)`    | Draws `image` at `(x, y)`. `w` and `h` default to the image's native size, `alpha` defaults to `1`.                        |

**Method:** `image:size() -> integer, integer` returns the image's width and
height in pixels.

## orpheus.window & orpheus.quit

| signature                            | what it does                                                                                    |
| ------------------------------------ | ----------------------------------------------------------------------------------------------- |
| `window.size() -> integer, integer`  | Returns the current window width and height.                                                    |
| `window.set_size(w, h)`              | Resizes the window.                                                                             |
| `window.set_min_size(w, h)`          | Sets the minimum allowed window size.                                                           |
| `window.set_title(title)`            | Updates the window title bar text.                                                              |
| `window.fullscreen(on?) -> boolean`  | Enables or disables fullscreen when `on` is passed, and returns the current fullscreen state.   |
| `window.set_fps(active, idle?)`      | Sets the active and idle FPS targets (clamped to `1..240`).                                     |
| `window.text_input(enabled)`         | Starts or stops SDL text input events (managed automatically by `ui.set_focus`).                |
| `window.mouse() -> x, y, left_down`  | Returns the current mouse position and whether the left button is held.                         |
| `window.clipboard(text?) -> string?` |                                                                                                 |
| `window.cursor(name)`                | Changes the mouse cursor. Valid names: `"arrow"`, `"hand"`, `"text"`, `"ew"`, `"ns"`, `"move"`. |
| `window.screenshot(path) -> boolean` | Saves the current window framebuffer as a BMP file.                                             |
| `O.quit(code?)`                      | Stops the main loop and exits with `code` (default `0`).                                        |
