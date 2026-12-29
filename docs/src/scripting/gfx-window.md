# Drawing & Window API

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
