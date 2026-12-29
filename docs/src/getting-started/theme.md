# Colors & Theme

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
