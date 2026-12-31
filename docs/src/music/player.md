# Player & Session State

`orpheus.player` controls playback on top of the low level audio engine
(`orpheus.audio`): playing tracks or playlists, stepping forward and back,
seeking, volume, shuffle/repeat modes, and saving or restoring your session
between restarts.

## Quick example

```lua
local O = orpheus
local player = O.player

-- Play the currently viewed playlist from the first track
player.play(O.view, 1)

-- Toggle playback, shuffle, and repeat mode
player.toggle()
player.set_shuffle(true)
player.cycle_repeat() -- "off" -> "all" -> "one" -> "off"

-- React whenever a new track starts playing
O.on("track_changed", function(track, queue, index)
    O.log("Now playing:", track:display(), "(" .. index .. "/" .. #queue.tracks .. ")")
end)
```

## Fields on orpheus.player

| field         | type                      | default | what it is                                                                   |
| ------------- | ------------------------- | ------- | ---------------------------------------------------------------------------- |
| `queue`       | `Playlist?`               | `nil`   | The playlist currently being played.                                         |
| `index`       | `integer?`                | `nil`   | 1-based position of `current` inside `queue.tracks`.                         |
| `current`     | `Track?`                  | `nil`   | The currently loaded or playing `Track`.                                     |
| `shuffle`     | `boolean`                 | `false` | Whether random track selection is enabled.                                   |
| `repeat_mode` | `"off" \| "all" \| "one"` | `off`   | Current repeat behavior.                                                     |
| `started_at`  | `integer?`                | `nil`   | Unix timestamp when the current track started playing (from `O.unix_time()`. |
| `history`     | `Track[]`                 | `{}`    | Previously played tracks used by `prev()` while shuffle is active.           |

## Playback functions

| signature                                              | what it does                                                                                                                                                                                                                                                  |
| ------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `player.play(what?, index?) -> boolean`                | With no arguments, resumes a paused/stopped track (or starts `player.queue`). With a `Playlist`, sets it as the queue and plays `index` (default `1`). With a `Track`, plays it from the current queue if present, or creates a temporary single-track queue. |
| `player.pause()`                                       | Pauses playback and emits `state_changed`.                                                                                                                                                                                                                    |
| `player.toggle()`                                      | Pauses if currently `"playing"`, otherwise calls `player.play()`.                                                                                                                                                                                             |
| `player.stop()`                                        | Stops playback and emits `state_changed`.                                                                                                                                                                                                                     |
| `player.next(auto?) -> boolean`                        | Advances to the next track (respecting `shuffle` and `repeat_mode`). When `auto = true` (used on `track_end`), `repeat_mode == "one"` replays the current track and reaching the end stops and emits `queue_finished(queue)`.                                 |
| `player.prev() -> boolean`                             | If playback position is past 3 seconds, seeks back to `0`. Otherwise goes to the previous track (popping from `history` in shuffle mode, wrapping if `repeat_mode == "all"`.                                                                                  |
| `player.seek(sec)`                                     | Seeks to `sec` seconds. Emits `seeked(sec)` on success.                                                                                                                                                                                                       |
| `player.seek_by(delta)`                                | Seeks forward or backward by `delta` seconds.                                                                                                                                                                                                                 |
| `player.volume(v?) -> number`                          | Gets the current volume. When `v` is passed, updates `audio.volume(v)` and emits `volume_changed(vol)`.                                                                                                                                                       |
| `player.set_shuffle(on)`                               | Sets `player.shuffle` (coerced to boolean) and emits `mode_changed`.                                                                                                                                                                                          |
| `player.cycle_repeat()`                                | Cycles `repeat_mode` through `"off"` -> `"all"` -> `"one"` -> `"off"` and emits `mode_changed`.                                                                                                                                                               |
| `player.state() -> "playing" \| "paused" \| "stopped"` | Returns the current playback state.                                                                                                                                                                                                                           |
| `player.position() -> number`                          | Returns the current playback position in seconds.                                                                                                                                                                                                             |
| `player.duration() -> number`                          | Return the decoder's duration in seconds (falling back to `current.duration` or `0`.                                                                                                                                                                          |
| `player.now() -> table?`                               | Returns a snapshot table of the current track and playback state, or `nil` if nothing is loaded (see below).                                                                                                                                                  |

> **Good to know:**
>
> - **Automatic skip on decode errors:** If a track fails to load, `player` logs
>   an error and automatically skips ahead up to 10 consecutive failures before
>   giving up and clearing `current`.
> - **Temporary queue upgrade:** If you open a single song from the CLI or
>   session restore while it's in your library, `player` automatically switches
>   its temporary single-track queue to `orpheus.library.all` once
>   `library_scanned` fires.

## player.now() snapshot

When a track is loaded, `player.now()` returns a plain table with these fields:

| field         | type       | what it is                               |
| ------------- | ---------- | ---------------------------------------- |
| `track`       | `Track`    | The current `Track` object.              |
| `path`        | `string`   | File path.                               |
| `title`       | `string`   | Track title.                             |
| `artist`      | `string?`  | Artist tag, if present.                  |
| `album`       | `string?`  | Album tag, if present.                   |
| `albumartist` | `string?`  | Album artist tag, if present.            |
| `tracknumber` | `integer?` | Track number (`current.track`).          |
| `duration`    | `number`   | Duration in seconds.                     |
| `position`    | `number`   | Current position in seconds.             |
| `state`       | `string`   | `"playing"`, `"paused"`, or `"stopped"`. |
| `started_at`  | `integer?` | Unix timestamp when the track startedd.  |
| `queue`       | `string?`  | Name of `player.queue`, if any.          |
| `index`       | `integer?` | Current 1-based index in `player.queue`. |

## Session persistence

When `O.config.restore_session` is `true`, orpheus automatically saves your
state to `<data>/session.lua` on `quit` and restores it on startup (unless
files or folders were passed on the command line).

Saved fields include `volume`, `shuffle`, `repeat_mode` and, if a track is
loaded, its `path`, `position`, and persistent `queue` name.

You can also call these manually:

- `player.save_session()`: writes `<data>/session.lua` immediately.
- `player.restore_session()`: reads `<data>/session.lua`, restores volume
  and modes, reloads the last track at its saved position (paused), and emits
  `track_changed`, `state_changed`, and `mode_changed`.
