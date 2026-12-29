# Events & Timers

## Events

`O.on(name, fn)` registers a handler and returns it, and `O.off(name, fn)`
removes it. A handler that returns `true` stops other handlers from running.
`O.emit(name, ...)` fires your own events.

| event                                        | arguments                                                         |
| -------------------------------------------- | ----------------------------------------------------------------- |
| `ready`                                      | after startup                                                     |
| `quit`                                       | on exit (playlists, the tag cache and the session are saved here) |
| `update` / `draw`                            | `(dt)` / `()`, every frame                                        |
| `track_changed`                              | `(track, queue, index)`                                           |
| `state_changed`                              | `(state)`                                                         |
| `track_end`                                  | `()`, the track played to the end (the player advances on it)     |
| `queue_finished`                             | `(queue)`                                                         |
| `seeked` / `volume_changed` / `mode_changed` |                                                                   |
| `playlist_changed`                           | `(playlist)`                                                      |
| `playlists_changed` / `view_changed`         | `()` / `(playlist)`                                               |
| `library_progress` / `library_scanned`       | `(done, total)` / `(count)`                                       |
| `mouse_down` / `mouse_up`                    | `(x, y, button, clicks)`                                          |
| `mouse_move` / `wheel`                       | `(x, y)` / `(dx, dy, x, y)`                                       |
| `key_down` / `key_up`                        | `(key, mods, repeat)`                                             |
| `text_input` / `drop`                        | `(text)` / `(path)`                                               |
| `resize` / `focus`                           | `(w, h)` / `(gained)`                                             |
| `error`                                      | `(message)`                                                       |

## Timers

```lua
local t = O.every(1, fn) O.after(0.5, fn) O.cancel(t)
O.time() -- monotonic seconds
O.unix_time()
```
