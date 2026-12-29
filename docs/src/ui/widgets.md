# Built-in Widgets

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

## Class Fields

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
