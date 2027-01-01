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

## orpheus.gfx - shapes & clipping

| signature                                    | what it does                                                                                           |
| -------------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| `gfx,rect(x, y, w, h, color)`                | Draws a filled rectangle.                                                                              |
| `gfx.outline(x, y, w, h, color, thickness?)` | Draws a rectangle outline (default `thickness = 1`).                                                   |
| `gfx.line(x1, y1, x2, y2, color)`            | Draws a 1 px line between two points.                                                                  |
| `gfx.poly(points, color)`                    | Draws a filled convex polygon from `{ x1, y1, x2, y2, x3, y3, ... }` (ignored if fewer than 3 points). |
| `gfx.clip(x, y, w, h)`                       | Pushes a clip rectangle intersected with the current clip region (stack limit: 64).                    |
| `gfx.unclip()`                               | Pops the top clip rectangle.                                                                           |

## orpheus.gfx - text & fonts

Missing glyphs are automatically filled in fron a fallback font via
fontconfig.

| signature                                     | what it does                                                           |
| --------------------------------------------- | ---------------------------------------------------------------------- |
| `gfx.text(str, x, y, color, font?) -> number` | Draws UTF-8 text at `(x, y)` and returns its rendered width in pixels. |
