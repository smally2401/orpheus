# Custom Widgets & Callbacks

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
