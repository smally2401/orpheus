# Geometry & Layout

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
