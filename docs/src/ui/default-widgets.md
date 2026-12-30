# Default Widgets

Before your `init.lua` runs, orpheus builds its default interface out of plain
widgets and attaches them to `orpheus.ui.root`. Every widget has a string `id`,
so you can grab any piece with `ui.get(id)` and tweak, hide, move, or remove it.
Here's a quick example:

```lua
local ui = orpheus.ui

-- Restyle the playing track highlight
ui.get("tracklist").row_fg = function(_, item)
    if item == orpheus.player.current then
        return orpheus.theme.accent
    end
end

-- Hide the status label in the top right corner
ui.get("status").visible = false

-- Shrink the tracklist from the left to make room for a 220px sidebar
local list = ui.get("tracklist")
list.x = 220
list.w = -10
```

## Widget tree

Here is the full default layout and every built-in widget ID:

| id            | type     | parent     | position & size               | what it does                                                                                            |
| ------------- | -------- | ---------- | ----------------------------- | ------------------------------------------------------------------------------------------------------- |
| `root`        | `Box`    | \-\-\-     | fills window                  | Top level container (`bg = theme.bg`, `border_width = 0`).                                              |
| `now_playing` | `Label`  | `root`     | `x=10, y=6, w=-10, h=28`      | Shows `title — artist · album`, or `"orpheus"` when nothing is loaded.                                  |
| `status`      | `Label`  | `root`     | `x=-10, y=6, w=260, h=28`     | Right-aligned status: `scanning done / total` while scanning, otherwise `<view.name> · <count> tracks`. |
| `tracklist`   | `List`   | `root`     | `x=10, y=40, w=-10, h=-64`    | Main table showing `O.view.tracks` with `#`, `Title`, `Artist`, `Album` and `Time` columns.             |
| `controls`    | `Box`    | `root`     | `x=0, y="100%-56", w=0, h=56` | Bottom bar holding the playback buttons, sliders, and timestamp.                                        |
| `prev`        | `Button` | `controls` | `x=10, y=12, w=36, h=32`      | Previous track (`ui.icons.prev`).                                                                       |
| `play`        | `Button` | `controls` | `x=50, y=12, w=44, h=32`      | Play / pause toggle (swaps between `ui.icons.play` and `ui.icons.pause`).                               |
| `next`        | `Button` | `controls` | `x=98, y=12, w=36, h=32`      | Next track (`ui.icons.next`).                                                                           |
| `seek`        | `Slider` | `controls` | `x=150, y=18, w=-300, h=20`   | Seek bar. Updates audio position when you release the mouse (`final == true`).                          |
| `time`        | `Label`  | `controls` | `x=-180, y=12, w=110, h=32`   | Displays `position / duration` (previews `seek.drag_value` while dragging).                             |
| `volume`      | `Slider` | `controls` | `x=-10, y=18, w=100, h=20`    | Master volume slider (updates live as you drag).                                                        |

> Tip: Both `now_plating` and `status` sit at `y=6`. `now_playing` stretches across
> the top while `status` is right-aligned on top of it. If you widen `status`, make sure
> `now_playing` still has enough room so their text doesn't overlap.

## Common tweaks

- **Move or resize:** Assign to `w.x`, `w.y`, `w.w`, or `w.h` directly.
- **Hide without deleting:** Set `w.visible = false` (or a `function(self)` returning a
  boolean).
- **Remove a widget:** Call `ui.remove("status")` or `ui.get("status"):remove()`.
- **Add to the bottom bar:** Pass `ui.get("controls")` as the second argument to
  `ui.add(widget, ui.get("controls"))`, or call `ui.get("controls"):add(widget)`.
- **Start completely from scratch:** Call `ui.clear()` to remove every child of `ui.root`.

## Default event handlers

In addition to widgets and keybindings, the default GUI registers two event listeners:

- `track_changed`: updates the window title to `<artist — title> · orpheus` and
  scrolls `tracklist` to `player.index` when `O.view == player.queue`.
- `drop`: calls `O.library.scan(path)` when you drag files or folders onto the window.
