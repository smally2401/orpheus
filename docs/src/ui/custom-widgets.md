# Custom Widgets & Callbacks

When the built-in widgets aren't quite enough, you can create your own widget
class with `Widget:extend` (or extend any existing class like `ui.Box` or
`ui.Button`).

Draw functions (`render`, `draw`, `draw_over`) receive **absolue window
coordinates** `(x, y, w, h)`. Mouse callbacks receive **local coordinates**
`(lx, ly)` relative to the widget's top left corner. Here's a quick example:

```lua
local O = orpheus
local ui = O.ui

local Spectrum = ui.Widget:extend {
    bars = 32,
    render = function(self, x, y, w, h)
        local bw = w / self.bars
        for i = 0, self.bars - 1 do
            local v = (math.sin(O.time() * 3 + i) + 1) / 2
            O.gfx.rect(x + i * bw, y + h * (1 - v), bw - 1, h * v, O.theme.accent)
        end
    end,
    on_click = function(self, lx, ly, button)
        O.player.toggle()
    end,
}

ui.add(Spectrum {
    x = 10,
    y = 40,
    w = 300,
    h = 80,
})
```

## Extending & lifecycle

When you call `Parent:extend(def)`, the new class inherits all methods and
defaults from `Parent`, and sets `cls.super = Parent` so you can call parent
methods if you override them.

| method      | arguments            | when it runs                                                                                         |
| ----------- | -------------------- | ---------------------------------------------------------------------------------------------------- |
| `init`      | `(self)`             | Once when the widget is constructed, right after its initial `children` are attached.                |
| `update`    | `(self, w, h)`       | Every visible frame, after layout computes `ax`, `ay`, `aw`, `ah` and before drawing.                |
| `render`    | `(self, x, y, w, h)` | Inside the default `draw`, right after `bg` is filled.                                               |
| `draw`      | `(self, x, y, w, h)` | Draws the widget itself. Override this instead of `render` if you want to replace `bg` handling too. |
| `draw_over` | `(self, x, y, w, h)` | After all children have been drawn, and right before `draw_border`.                                  |

## Event callbacks

| callback                | arguments                           | notes                                                                 |
| ----------------------- | ----------------------------------- | --------------------------------------------------------------------- |
| `on_click`              | `(self, lx, ly, button, clicks)`    | Left/middle click released inside the widget.                         |
| `on_right_click`        | `(self, lx, ly)`                    | Right click released inside the widget.                               |
| `on_mouse_down`         | `(self, lx, ly, button, clicks)`    | Mouse button pressed on the widget.                                   |
| `on_mouse_up`           | `(self, lx, ly, button)`            | Mouse button released after pressing this widget.                     |
| `on_drag`               | `(self, lx, ly)`                    | Mouse moved while held down after pressing this widget.               |
| `on_mouse_move`         | `(self, lx, ly)`                    | Mouse moved over the widget while no button is held.                  |
| `on_enter` / `on_leave` | `(self)`                            | Cursor entered or left the widget (called directly, does not bubble). |
| `on_wheel`              | `(self, dy, dx)`                    | Mouse wheel scrolled over the widget.                                 |
| `on_key`                | `(self, key, mods, combo, repeat_)` | Key pressed while focused (`combo` is e.g. `"ctrl+f"`).               |
| `on_text`               | `(self, text)`                      | Typed text while focused and `wants_text = true`.                     |
| `on_focus` / `on_blur`  | `(self)`                            | Focus gained or lost (called directly, does not bubble).              |

## Event bubbling

Mouse, wheel, keyboard, and text events bubble from the deepest target widget
up through `parent` until a widgte handles them:

- If a widget defines a matching callback, it is called.
- Returning anything other than `false` (including `nil`) **stops** the event
  from bubbling further.
- Return `false` explicitly if you want parent widgets to keep receiving the
  event (for example, `TextInpu` returns `false` for `ctrl+...` combos so
  global shortcuts keep working while you type).

> **Tip**: You can also trigger bubbling manually inside your own custom
> widgets with `ui.bubble(widget, "method_name", ...)`.
