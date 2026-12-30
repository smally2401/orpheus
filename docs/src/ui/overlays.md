# Overlays (Popups, Prompts & Toasts)

Overlays are widgets drawn on top of the normal widget tree, ideal for
right click menus, quick text prompts, notification toasts, or your own custom
dialogs. orpheus provides three ready-made helpers (`ui.popup`, `ui.prompt`, and
`ui.notify`) plus `ui.open` / `ui.close` for rolling your own.

## Quick example

```lua
local ui = orpheus.ui

-- Context menu at the mouse cursor (or pass explicit x, y)
ui.popup({
    { text = "Play", action = function()
        orpheus.player.play()
    end },
    { text = "Shuffle", checked = orpheus.player.shuffle, action = function()
        orpheus.player.set_shuffle(not orpheus.player.shuffle)
    end },
    "-",
    { text = "Delete", disabled = true },
})

-- Modal text prompt
ui.prompt("Playlist name", "Favorites", function(name)
    orpheus.playlist.create(name)
end)

-- Temporary toast notification
ui.notify("Saved!", 3)
```

## ui.popup(items, x?, y?) -> Widget

Opens a floating context menu clamped inside the window bounds.

- `items`: array where each entry is either `"-"` (a horizontal divider) or a
  table with:
    - `text` (`string`): label to display.
    - `action` (`function(item)?`): called after the menu closes when clicked.
    - `checked` (`boolean?`): draws a checkmark (`✓`) in `theme.accent`.
    - `disabled` (`boolean?`): dims the item and ignores clicks.
- `x`, `y` (`number?`): window coordinates for the menu's top left corner.
  Defaults to `ui.mouse_x`, `ui.mouse_y`.

Popup menus are non-modal (`modal = false`) and close automatically when you
click an item, click outside, or press `Escape`.

## ui.prompt(title, default?, fn) -> Widget

Opens a centered 360x110 modal dialog containing a title label, a focused
`TextInput`, and **ok** / **cancel** buttons.

- `title` (`string`): heading shown above the input field.
- `default` (`string?`): initial text in the input (defaults to `""`).
- `fn` (`function(text)`): called when the user presses `Enter` or clicks **ok**,
  as long as the text is non-empty (`text ~= ""`). Pressing `Escape` or clicking
  **cancel** closes the prompt without calling `fn`.

## ui.notify(text, seconds?, color?) -> Widget

Shows a centered toast notification near the bottom of the window (`y = -70`)
that dismisses itself automatically.

- `text` (`any`): converted with `tostring`. Only the first line is
  displayed, and the toast width is capped at 700 px.
- `seconds` (`number?`): time before auto-closing (defaults to `3`).
- `color` (`Color?`): sets both the text color and border color (defaults to
  `theme.fg` for text and `theme.border` for the border).

Toasts use `modal = false` and `pass_through = true`, so you can click right
through them to the controls underneath.

## Custom overlays: ui.open & ui.close

You can turn any widget into an overlay with `ui.open(widget)` and dismiss it
with `ui.close(widget)`. Overlay widgets support three extra fields:

| field         | type              | default | what it does                                                              |
| ------------- | ----------------- | ------- | ------------------------------------------------------------------------- |
| `modal`       | `boolean`         | `true`  | Blocks mouse clicks and global keybindings behind the overlay while open. |
| `dismissable` | `boolean`         | `true`  | Closes the overlay when clicking outside it or pressing `Escape`.         |
| `on_close`    | `function(self)?` | `nil`   | Optional callback run when `ui.close(widget)` removes the overlay.        |

```lua
local ui = orpheus.ui

local dialog
dialog = ui.Box {
    x = function(_, pw)
        return math.floor((pw - 260) / 2)
    end,
    y = function(_, _, ph)
        return math.floor((ph - 100) / 2)
    end,
    w = 260,
    h = 100,
    bg = function()
        return orpheus.theme.panel
    end,
    border_width = 1,
    children = {
        ui.Label { x = 12, y = 12, w = -12, h = 24, text = "Hello from an overlay!" },
        ui.Button {
            x = -12, y = -12, w = 72, h = 26,
            text = "Close",
            action = function()
                ui.close(dialog)
            end,
        },
    },
}

ui.open(dialog)
```

**Good to know:** `ui.open(w)` registers the widget's `id` (and its
children's IDs) with `ui.get`, and `ui.close(w)` unregisters them and clears
focus if the overlay held it.
