# Colors & Theme

Everything visual in orpheus pulls its colors, spacing, and default font from
`orpheus.theme`. You can change the global theme in `init.lua` or override
individual widgets on top of it.

## Quick example

```lua
local O = orpheus
local theme = O.theme

theme.bg = "#16171d"
theme.panel = "#1d1e26"
theme.accent = "#e0a458"
theme.border_width = 1
theme.font = O.gfx.font("Inter", 14)
```

## Color formats

Anywhere orpheus expects a color, you can pass:

- Hex strings: `"#rgb"`, `"#rgba"`, `"#rrggbb"`, or `"#rrggbbaa"` (the
  leading # is optional).
- RGBA tabkes: `{ r, g, b }` or `{ r, g, b, a }` with numbers from `0` to
  `255` (missing `a` defaults to `255`).

## `orpheus.theme`

| key             | type            | default     | what it styles                                                         |
| --------------- | --------------- | ----------- | ---------------------------------------------------------------------- |
| `bg`            | `Color`         | `"#1b1c22"` | Window background.                                                     |
| `fg`            | `Color`         | `"#d9dae3"` | Primary text and icons.                                                |
| `dim`           | `Color`         | `#8b8d9c`   | Secondary text (status, timestamps, placeholders, disabled items).     |
| `accent`        | `Color`         | `#6aa3ff`   | Slider fill, focus outline, text caret, popup checkmarks.              |
| `panel`         | `Color`         | `"#23242c"` | Lists, text inputs, popups, prompts, and toasts.                       |
| `border`        | `Color`         | `"#363844"` | Border color for framed widgets (`Box`, `List`, `TextInput`, `Image`). |
| `border_width`  | `number`        | `0`         | Default border thickness in pixels for framed widgets.                 |
| `button`        | `Color`         | `"#2d2f39"` | Button background.                                                     |
| `button_hover`  | `Color`         | `"#393c48"` | Button background while hovered.                                       |
| `button_active` | `Color`         | `"#4a4e5e"` | Button background while pressed or `active = true`.                    |
| `selection`     | `Color`         | `"#34466a"` | Selected list rows and hovered popup items.                            |
| `row_alt`       | `Color \| nil`  | `"#202128"` | Alternating ("zebra") row backgrounds in lists (`nil` disables it).    |
| `playing`       | `Color`         | `"#8fbcff"` | Text color of the currently playing track in the tracklist.            |
| `error`         | `Color`         | `"#ff6b6b"` | Error toast text and border color.                                     |
| `scrollbar`     | `Color`         | `"#3d404c"` | List scrollbar thumb color.                                            |
| `font`          | `Font \| nil`   | `nil`       | Theme font (`nil` uses the built-in 14 px `"sans-serif"` default).     |
| `padding`       | `number`        | `6`         | Default inner padding in pixels (input, popups, list cells).           |
| `row_height`    | `number \| nil` | `nil`       | List and popup row height in pixels (`nil` = `font line height + 6`).  |

## Fonts

Use `orpheus.gfx.font(spec, size)` to load a font by fontconfig name (like
`"Inter"` or `"monospace:bold"`) or by file path (if `spec` contains `/`):

```lua
local f, err = O.gfx.font("Inter", 14)
if f then
	O.theme.font = f
end
```

If `O.gfx.font(...)` can't find the font, it returns `nil, err`, so assigning it
directly to `theme.font` safely keeps the default font. You can also replace the
global fallback font itself with `O.gfx.default_font(font)`.

> Tip: Missing glyphs (like Japanese or symbols) are automatically filled in
> from a fallback font via fontconfig.

## Per-widget overrides & dynamic colors

Any widget can override theme values with its own fields (`bg`, `fg`, `border`,
`border_width`, `font`, `padding`, `bg_hover`, `bg_active`, `fill`, `knob`,
`selection_bg`, `header_bg`, `header_fg`, and so on).

Even better, fields can be functions `function(self)` that are re-evaluated
every frame:

```lua
local ui = O.ui
local player = O.player

ui.get("controls").bg = "#111217"

ui.get("tracklist").border_width = 2
ui.get("tracklist").border = "#e0a458"

ui.get("seek").fill = function()
    return player.state() == "paused" and "#666" or theme.accent
end
```
