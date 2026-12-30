# Geometry & Layout

Every widget is positioned and sized relative to its parent using four fields:
`x`, `y`, `w`, and `h`. All four are optional and default to `0`, which is
why leaving `w` and `h` off a widget makes it automatically fill its parent.
Here's a quick example:

```lua
local ui = orpheus.ui

-- A bar pinned to the bottom, full width, 56 px tall
local bar = ui.Box {
    x = 0,
    y = "100%-56",
    w = 0,
    h = 56,
}

-- A 100 px slider anchored 10 px from the right edge of the bar
bar:add(ui.Slider {
    x = -10,
    y = 18,
    w = 100,
    h = 20,
})

-- A centered 360×110 box using functions
local panel = ui.Box {
    x = function(_, pw) return (pw - 360) / 2 end,
    y = function(_, _, ph) return (ph - 110) / 2 end,
    w = 360,
    h = 110,
}
```

## Accepted values

| value                          | meaning                                                                                              |
| ------------------------------ | ---------------------------------------------------------------------------------------------------- |
| `10`                           | 10 px from the left/top edge, or 10 px wide/tall.                                                    |
| `x = -10` (with fixed `w > 0`) | Right edge sits 10 px from the parent's right edge (`pw - w + x`). Same for `y` and bottom edge.     |
| `w = 0` or `nil`               | Stretch from `x` to the parent's right edge. Same for `h` and bottom edge.                           |
| `w = -10`                      | Stretch from `x` to 10 px short of the parent's right edge (`pw - x - 10`).                          |
| `"50%", "100%-56", "25%+8"`    | Percentage of the parent's width/height, plus an optional pixel offset (no spaces allowed).          |
| `function(self, pw, ph)`       | Computed every frame from the parent's width and height, may return a number or a percentage string. |

Good to know:

- **Both negative:** If `w` (or `h`) is `<= 0` _and_ `x` (or `y`) is negative, the start edge
  snaps to `0` and the size becomes `parent_size + size`.
- **Bad percentage strings:** Strings that don't match `<number>%[+/-<number>]` (for
  example `"100% - 56" with spaces`) raise a Lua error.
- **Whole pixels:** All computed `x`, `y`, `w`, and `h` values are rounded down with
  `math.floor()`.

## Computed screen coordinates

During each frame, orpheus writes each visibe widget's final screen space
bounds back onto the widget table:

| field          | meaning                                      |
| -------------- | -------------------------------------------- |
| `w.ax`, `w.ay` | Absolute top left position in window pixels. |
| `w.aw`, `w.ah` | Computed width and height in pixels.         |

These are useful inside callbacks or custom widgets when you need to anchor a
popup menu or check exact dimensions (note that they are only populated after
the widget has been drawn at least once).

## Clipping & stacking order

- **Clipping:** Children are clipped to their parent's bounds by default. Set
  `clip = false` on a widget if you want it (or its children) to draw outside
  its box.
- **Stacking:** Later siblings are drawn on top of earlier ones and receive
  mouse hits first. Use `w:raise()` to move a widget to the front of its
  parent's `children` list, or `w:lower()` to send it to the back.
