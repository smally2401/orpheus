# Default Widgets

| id                   | class  | what it is                             |
| -------------------- | ------ | -------------------------------------- |
| `now_playing`        | Label  | title / artist / album line at the top |
| `status`             | Label  | "library · N tracks" / scan progress   |
| `tracklist`          | List   | tracks of the current view (`O.view`)  |
| `controls`           | Box    | bottom bar, parent of the next five    |
| `prev` `play` `next` | Button | transport                              |
| `seek`               | Slider | position                               |
| `time`               | Label  | `1:23 / 4:56`                          |
| `volume`             | Slider | volume                                 |

```lua
	ui.get("volume"):remove() -- drop a widget
	ui.get("tracklist").x = 220 -- move it
	ui.get("now_playing").visible = false -- hide it
	ui.get("tracklist").columns[5] = nil -- drop the Time column
	table.insert(ui.get("tracklist").columns, 2, {
		title = "Year",
		width = 50,
		key = "year",
	})
	ui.clear() -- start from an empty window
```
