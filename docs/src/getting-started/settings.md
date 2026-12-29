# Settings & Paths

Runtime behavior is controlled through `orpheus.config`, while `orpheus.paths`
gives you the directories orpheus uses for your config, playlists, cache, and
music.

## Quick example

```lua
local = orpheus

O.config.music_dirs = { O.paths.music, "/mnt/nas/music" }
O.config.library_sort = "artist,year,album,track"
O.config.restore_session = true
O.window.set_fps(60, 10)
```

## `orpheus.config`

All fields below can be changed directly in `init.lua`:

| field             | type                        | default                                  | what it does                                                                                  |
| ----------------- | --------------------------- | ---------------------------------------- | --------------------------------------------------------------------------------------------- |
| `music_dirs`      | `string[]`                  | `{ O.paths.music }`                      | Directories scanned on startup and when calling `orpheus.library.rescan()`.                   |
| `extensions`      | `string[]`                  | `{ "mp3", "flac", "ogg", "oga", "wav" }` | File extensions included when scanning directories (case-insensitive).                        |
| `autoscan`        | `boolean`                   | `true`                                   | Automatically rescan `music_dirs` on startup (unless files/folders were passed on the CLI).   |
| `library_sort`    | `string \| function \| nil` | `"albumartist,album,disc,track,path"`    | Sort spec applied after scanning finishes. Set to `nil` to keep scan order.                   |
| `restore_session` | `boolean`                   | `true`                                   | Save and restore volume, shuffle/repeat modes, and the last played track and position.        |
| `scan_budget`     | `number`                    | `0.008`                                  | Time budget in seconds per frame spent reading tags during a scan, keeping the UI responsive. |

> Tip: If you want to _add_ a folder without losing the default `~/Music`
> folder, either include `O.paths.music` in the table or append with
> `table.insert(O.config.music_dirs, "/path/to/more")`.

## Frame rate

`orpheus.window.set_fps(active, idle?)` controls how fast the UI updates:

- `active` (`integer`, default `60`): target FPS while you are moving the mouse
  or typing (clamped to `1..240`).
- `idle` (`integer`, default `10`): target FPS after 750 ms with no input, so an
  idle player uses very little CPU (clamped to `1..240`).

## `orpheus.paths`

`orpheus.paths` is a read-only table of resolved directories for your system:

| field    | Linux (default)                    | Windows                  | what's inside                                                                   |
| -------- | ---------------------------------- | ------------------------ | ------------------------------------------------------------------------------- |
| `config` | `~/.config/orpheus`                | `%LOCALAPPDATA%\orpheus` | Your `init.lua` and any Lua modules you `require`.                              |
| `data`   | `~/.local/share/orpheus`           | `%LOCALAPPDATA%\orpheus` | Saved platlists (`playlists/*.m3u`) and `session.lua`.                          |
| `cache`  | `~/.cache/orpheus`                 | `%LOCALAPPDATA%\orpheus` | Tag cache (`library.lua`). Safe to delete anytime.                              |
| `music`  | XDG Music dir (`~/Music` fallback) | User Music folder        | Default directory in `O.config.music_dirs`.                                     |
| `home`   | `$HOME`                            | User profile folder      | Your home directory, handy for building paths like `O.paths.home .. "/Albums"`. |

_(On Linux, `config`, `data`, and `cache` respect `$XDG_CONFIG_HOME`,
`$XDG_DATA_HOME` and `$XDG_CACHE_HOME` when set.)_

You can also read `orpheus.config_file` to see the exact config file path that
was loaded (`init.lua`, or the file passed via `--config`).
