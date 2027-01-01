# Events & Timers

orpheus runs on a simple event bus and a built-in timer scheduler. You can
listen for playback, library, UI, and input events with `orpheus.on`, emit your
own custom events, and schedule one-off or repeating callbacks with
`orpheus.after` and `orpheus.every`.

## Quick example

```lua
local O = orpheus

-- React when a track starts playing
local on_track = O.on("track_changed", function(track, queue, index)
    O.log("Now playing:", track:display())
end)

-- Later, if you want to remove that listener:
-- O.off("track_changed", on_track)

-- Run a callback once after 0.5 seconds
O.after(0.5, function()
    O.ui.notify("Hello from a timer!", 2)
end)

-- Poll something every 10 seconds (and cancel it whenever you like)
local timer = O.every(10, function(t)
    if O.player.state() == "playing" then
        O.log("Still playing:", O.player.current.title)
    end
end)
-- O.cancel(timer)
```

## Event functions

| signature                      | what it does                                                                                                                                                          |
| ------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `O.on(name, fn) -> fn`         | Registers `fn` for event `name` and returns `fn` so you can easily pass it to `O.off` later.                                                                          |
| `O.off(name, fn)`              | Removes all registrations of `fn` from event `name`.                                                                                                                  |
| `O.emit(name, ...) -> boolean` | Fires event `name` with the given argyments. Runs handlers in registration order, if any handler returns `true`, stops calling remaining handlers and returns `true`. |

Handlers run inside a protected call (`xpcall`), so an error inside a listener
prints a traceback and triggers the `error` even instead of crashing orpheus.
`O.emit` also iterates over a snapshot of the listener list, so it is safe to
call `O.on` or `O.off` from inside an event handler.

## Built-in events

### Lifecycle & frame

| event    | arguments   | when it fires                                                                 |
| -------- | ----------- | ----------------------------------------------------------------------------- |
| `ready`  | `()`        | Once startup (config, session restore, and initial scan kickoff) is complete. |
| `quit`   | `()`        | On exit (playlists, the tag cache, and session state are saved here).         |
| `update` | `(dt)`      | Every frame, after timers run. `dt` is the delta time in seconds.             |
| `draw`   | `()`        | Every visible frame (used by `ui.draw`.                                       |
| `error`  | `(message)` | Whenever `O.error(msg)` is called (shows a red toast in the default UI).      |

### Playback & audio

| event                        | arguments               | when it fires                                                                       |
| ---------------------------- | ----------------------- | ----------------------------------------------------------------------------------- |
| `track_changed`              | `(track, queue, index)` | A new track starts playing or is restored from the session.                         |
| `state_changed`              | `(state)`               | Playback state changes (`"playing"`,                                                |
| `"paused"`, or `"stopped"`). |
| `track_end`                  | `()`                    | The current trakc finished playing naturally (`player` listens to this to advance). |
| `queue_finished`             | `(queue)`               | Playback reached the end of the queue with `repeat_mode ~= "all"`.                  |
| `seeked`                     | `(seconds)`             | `player.seek` succeeded.                                                            |
| `volume_changed`             | `(volume)`              | `player.volume(v)` changed the volume.                                              |
| `mode_changed`               | `()`                    | Shuffle or repeat mode changed (or was restored from session).                      |

### Library, playlists & view

| event               | arguments       | when it fires                                                                  |
| ------------------- | --------------- | ------------------------------------------------------------------------------ |
| `library_progress`  | `(done, total)` | As background scanning processes tracks.                                       |
| `library_scanned`   | `(count)`       | Background scanning finished and `library.tracks` is sorted.                   |
| `playlist_changed`  | `(playlis)`     | Tracks were added, removed, moved, cleared, shuffled, or sorted in `playlist`. |
| `playlists_changed` | `()`            | A saved playlist was created, deleted, renamed or loaded.                      |
| `view_changed`      | `(playlist)`    | `O.show(playlist)` changed `O.view`.                                           |

### Window & input

| event         | arguments                | when it fires                                           |
| ------------- | ------------------------ | ------------------------------------------------------- |
| `mouse_down`  | `(x, y, button, clicks)` | Mouse button pressed.                                   |
| `mouse_up`    | `(x, y, button, clicks)` | Mouse button released.                                  |
| `mouse_move`  | `(x, y)`                 | Mouse moved inside the window.                          |
| `mouse_leave` | `()`                     | Mouse cursor left the window.                           |
| `wheel`       | `(dx, dy, x, y)`         | Mouse wheel scrolled                                    |
| `key_down`    | `(key, mods, repeat_)`   | Key pressed (`repeat_` is `true` for key repeats).      |
| `key_up`      | `(key, mods)`            | Key released.                                           |
| `text_input`  | `(text)`                 | UTF-8 text typed while a `wants_text` widget has focus. |
| `drop`        | `(path)`                 | File or folder dropped onto the window.                 |
| `resize`      | `(w, h)`                 | Window resized.                                         |
| `focus`       | `(gained)`               | Window gained (`true`) or lost (`false`) focus.         |

## Timers & clocks

| signature                        | what it does                                                                 |
| -------------------------------- | ---------------------------------------------------------------------------- |
| `O.after(delay, fn) -> timer`    | Runs `fn(timer)` once after `delay` seconds.                                 |
| `O.every(interval, fn) -> timer` | Runs `fn(timer)` repeatedly every `interval` seconds.                        |
| `O.cancel(timer)`                | Marks `timer` as cancelled so it won't fire again (safe to call with `nil`). |
| `O.time() -> number`             | Monotonic time in seconds since startup.                                     |
| `O.unix_time() -> number`        | Current Unix timestamp in seconds.                                           |

> **Good to know:** Timers run inside the main frame loop right before
> `update`. WHen the window is idle, frame pacing follows `idle_fps` (default
> 10 FPS), so very short timers may fire slightly rounded to the next frame.
