# Built-in Widgets

orpheus includes eight widget classes ready to drop into your layout:
`ui.Widget`, `ui.Box`, `ui.Label`, `ui.Button`, `ui.Slider`, `ui.TextInput`,
`ui.Image`, and `ui.List`.

To create a widget, call its class with a table of fields, then attach it to
`ui.root` (or any parent widget) with `ui.add` or `parent:add`. Here's a
quick example:

```lua
local ui = orpheus.ui
local player = orpheus.player

-- A toggle button whose text and pressed state update automatically
ui.add(ui.Button {
    id = "shuffle_btn",
    x = -10,
    y = 6,
    w = 88,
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

-- A live clock added to the bottom controls bar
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

Most visual fields (like `text`, `fg`, `bg`, `visible`, `value`, `items`, and
`active`) accept either a plain value or a `function(self)` that is
re-evaluated every frame.

## Managing the widget tree

These helpers live on `orpheus.ui`:

| function             | what it does                                                         |
| -------------------- | -------------------------------------------------------------------- |
| `ui.add(w, parent?)` | Attaches `w` to `parent` (defaults to `ui.root`) and returns `w`.    |
| `ui.get(id)`         | Returns the attached widget with the given `id`, or `nil`.           |
| `ui.remove(w_or_id)` | Removes a widget (by object or `id`) from its parent and returns it. |
| `ui.clear()`         | Removes all children from `ui.root`.                                 |
| `ui.set_focus(w)`    | Moves keyboard focus to `w` (or clears focus when `nil`).            |
| `ui.invalidate()`    | Marks cached list views dirty so they rebuild on the next frame.     |

## Common fields & methods (all widgets)

Every built-in widget inherits from `ui.Widget`:

| field              | type                                 | default        | what it does                                                                  |
| ------------------ | ------------------------------------ | -------------- | ----------------------------------------------------------------------------- |
| `id`               | `string?`                            | `nil`          | Optional unique name for lookup via `ui.get(id)`.                             |
| `x`, `y`, `w`, `h` | geometry                             | `0`            | Position and size relative to the parent.                                     |
| `visible`          | `boolean \| function(self): boolean` | `true`         | Hides the widget and its children when `false`.                               |
| `bg`               | `Color?`                             | `nil`          | Background fill color (many subclasses fall back to a theme color).           |
| `border`           | `Color?`                             | `theme.border` | Border color when `border_width > 0`.                                         |
| `border_width`     | `number?`                            | `nil`          | Border thickness in pixels. Framed widgets fall back to `theme.border_width`. |
| `clip`             | `boolean`                            | `true`         | Clips draawing and children to this widget's rectangle when not `false`.      |
| `cursor`           | `string?`                            | `"arrow"`      | Mouse cursor while hovering (e.g. `"hand"`, `"text"`, `"arrow"`).             |
| `focusable`        | `boolean`                            | `false`        | Allows the widget to receive keyboard focus on click.                         |
| `wants_text`       | `boolean`                            | `false`        | Enables SDL text input events while focused.                                  |
| `pass_through`     | `boolean`                            | `false`        | Ignores mouse hits so clicks pass through to whatever is underneath.          |
| `children`         | `Widget[]`                           | `{}`           | Child widgets attached to this widget.                                        |

Useful methods on every widget:

- `w:add(child, index?)`: adds `child` (at `index`, or at the end) and returns `child`.
- `w:remove()`: detaches `w` from its parent and returns `w`.
- `w:raise()` / `w:lower()`: moves `w` to the top or bottom of its parent's stacking order.
- `w:find(id)`: searches `w`'s descendants for `id` and returns the widget or `nil`.
- `w:contains(x, y)`: returns `true` if window coordinates `(x, y)` are inside `w` (and
  `w` was drawn this frame).
- `w:is_focused()` / `w:is_hovered()` / `w:is_pressed()`: current interaction state
  booleans.
- `w:get(key, theme_key?)`: reads `self[key]` (falling back to `theme[theme_key]`)
  and calls it if it's a function.

## ui.Box

A plain framed container (`framed = true`). It draws its `bg` (if set), its
children, and its border using `theme.border_width` unless overridden.

## ui.Label

Displays a single line of text, automatically truncated with an ellipsis if it
doesn't fit.

| field     | type                            | default      | what it does                              |
| --------- | ------------------------------- | ------------ | ----------------------------------------- |
| `text`    | `any`                           | `nil`        | Text to show (converted with `tostring`). |
| `fg`      | `Color`                         | `theme.fg`   | Text color.                               |
| `font`    | `Font?`                         | `theme.font` | Font override.                            |
| `align`   | `"left" \| "center" \| "right"` | `"left"`     | Horizontal text alignment.                |
| `padding` | `number`                        | `0`          | Horizontal inner padding in pixels.       |

## ui.Button

Clickable button with hover, pressed, and active styling, using a `"hand"`
cursor.

| field                           | type                                 | default             | what it does                                                     |
| ------------------------------- | ------------------------------------ | ------------------- | ---------------------------------------------------------------- |
| `text`                          | `any`                                | `nil`               | Label shown when `icon` is not set.                              |
| `icon`                          | `function(self, x, y, w, h, color)?` | `nil`               | Custom icon draw function (overrides `text`).                    |
| `action`                        | `function(self, button)?`            | `nil`               | Called when clicked (`button` is the mouse button number).       |
| `active`                        | `boolean \| fun(self): boolean`      | `false`             | Draws the button in its pressed (`bg_active`) state when `true`. |
| `align`                         | `"left" \| "center" \| "right"`      | `"center"`          | Text alignment.                                                  |
| `bg` / `bg_hover` / `bg_active` | `Color`                              | theme button colors | Background color overrides.                                      |
| `fg`                            | `Color`                              | `theme.fg`          | Text / icon color.                                               |
| `font`                          | `Font?`                              | `theme.font`        | Font override.                                                   |
| `padding`                       | `number`                             | `theme.padding`     | Horizontal inner padding in pixels.                              |

Built-in icons live on `ui.icons`: `play`, `pause`, `next`, `prev`, and `stop`.

## ui.Slider

A horizontal bar mapped to values between `0` and `1`. Supports clicking,
dragging, and scrolling the mouse wheel.

| field                  | type                          | default                    | what it does                                                                                 |
| ---------------------- | ----------------------------- | -------------------------- | -------------------------------------------------------------------------------------------- |
| `value`                | `number \| fun(self): number` | `0`                        | Current value in `[0, 1]`.                                                                   |
| `on_change`            | `function(self, v, final)?`   | `nil`                      | Called on click/drag (`final = false`), release (`final = true`) and wheel (`final = true`). |
| `step`                 | `number`                      | `0.05`                     | Amount added per mouse-wheel tick.                                                           |
| `track_height`         | `numer?`                      | `h / 3`                    | Thickness of the slider track (minimum 2 px).                                                |
| `bg` / `fill` / `knob` | `Color`                       | `button` / `accent` / `fg` | Track, filled progress, and knob colors.                                                     |

While the user is dragging, `self.drag_value` holds the live preview value
(`nil` otherwise).

## ui.TextInput

Single-line text input (`framed = true`, `focusable = true`,
`wants_text = true`, `cursor = "text"`).

| field                    | type                    | default                        | what it does                                     |
| ------------------------ | ----------------------- | ------------------------------ | ------------------------------------------------ |
| `text`                   | `string`                | `""`                           | Current text content.                            |
| `placeholder`            | `string?`               | `nil`                          | Dim hint shown when empty and unfocused.         |
| `on_change`              | `function(self, text)?` | `nil`                          | Called whenever the text changes.                |
| `on_submit`              | `function(self, text)?` | `nil`                          | Called when pressing Enter / Keypad Enter.       |
| `on_cancel`              | `function(self)?`       | `nil`                          | Called when pressing Escape (also clears focus). |
| `bg` / `fg` / `dim`      | `Color`                 | `panel` / `fg` / `dim`         | Background, text, and placeholder colors.        |
| `caret` / `focus_border` | `Color`                 | `theme.accent`                 | Blinking caret and focused outline color.        |
| `font` / `padding`       | `Font?` / `number`      | `theme.font` / `theme.padding` | Font and inner padding overrides.                |

**Method:** `input:set_text(t)` updates `text` and triggers `on_change` if it changed.

**Built-in keys:** `Backspace` deletes the last UTF-8 character, `Ctrl+Backspace` clears the field,
`Ctrl+C` copies the text, and `Ctrl+V` pastes from the clipboard (newlines become spaces).

## ui.Image

Displays a loaded image (`framed = true`), scaled according to `fit`.

| field         | type                                | default     | what it does                                           |
| ------------- | ----------------------------------- | ----------- | ------------------------------------------------------ |
| `image`       | `Image?`                            | `nil`       | Image handle (or a function returning one).            |
| `fit`         | `"contain" \| "cover" \| "stretch"` | `"contain"` | How the image scales inside the widget bounds.         |
| `alpha`       | `number`                            | `1`         | Opacity from `0` to `1`.                               |
| `placeholder` | `function(self, x, y, w, h)?`       | `nil`       | Optional fallback draw function when `image` is `nil`. |

## ui.List

Scrollable multi-column table (`framed = true`, `focusable = true`) with
Ctrl/Shift multi-selection, scrollbar draggin, and keyboard navigation (`Up`,
`Down`, `PageUp`, `PageDown`, `Home`, `End`, `Ctrl+A`, `Enter`).

| field             | type                                         | default                  | what it does                                                                       |
| ----------------- | -------------------------------------------- | ------------------------ | ---------------------------------------------------------------------------------- |
| `items`           | `table [] \| function(self): table[]`        | `{}`                     | Source array of items.                                                             |
| `columns`         | `Column[]`                                   | `{ { get = tostring } }` | Column definitions (see below).                                                    |
| `header`          | `boolean`                                    | `false`                  | Shows a clickable header bar when `true`.                                          |
| `filter`          | `function(item): boolean`                    | `nil`                    | Optional predicate to hide rows without mutating `items`.                          |
| `row_height`      | `number?`                                    | `ui.row_height(font)`    | Row height in pixels.                                                              |
| `row_fg`          | `function(self, item, index): Color?`        | `nil`                    | Per-row text color override.                                                       |
| `empty_text`      | `string \| function(self): string`           | `nil`                    | Centered message shown when there are no visible rows.                             |
| `selection`       | `table<any, true>`                           | `{}`                     | Set of currently selected items.                                                   |
| `scroll`          | `number`                                     | `0`                      | Vertical scroll offset in pixels.                                                  |
| `cursor_index`    | `integer?`                                   | `nil`                    | Focused/active row index.                                                          |
| `on_select`       | `function(self, item, index)?`               | `nil`                    | Called when selection moves to a row.                                              |
| `on_activate`     | `function(self, item, index)?`               | `nil`                    | Called on double click or Enter.                                                   |
| `on_header_click` | `function(self, col)?`                       | `nil`                    | Called when a column header is clicked.                                            |
| `on_item_menu`    | `function(self, item, index, abs_x, abs_y)?` | `nil`                    | Called on right click over a row (coordinates are window-relative for `ui.popup`). |

Each column table in `column` accepts:

- `title` (`string`): header label.
- `key` (`string?`): field name read from each item.
- `get` (`function(item, index): any`): custom cell formatter (takes priority over `key`).
- `width` (`number?`): pixels if `> 1`, fraction of list width if `<= 1`, or `nil` to share the
  remainin space evenly.
- `align` (`"left" | "center" | "right"`, default `"left"`).
- `fg` (`Color?`): column text color override.

Useful `List` methods:

- `list:rows()`: returns the cached, filtered array of visible rows.
- `list:selected_items()`: returns an array of selected items (falls back to
  `cursor_index` if `selection` is empty).
- `list:select_index(i, mode?)`: selects row `i` (`mode` can be `"toggle"`, `"range"`,
  or `nil`).
- `list:scroll_to(i)`: scrolls just enough to make row `i` visible.
- `list:refresh()`: forces the filtered row cache to rebuild on the next draw.
