# Settings & Paths

```lua
O.config.music_dirs = { O.paths.music, "/mnt/nas/music" }
O.config.extensions = { "mp3", "flac", "ogg", "oga", "wav" }
O.config.autoscan = true -- rescan music_dirs at startup
O.config.library_sort = "albumartist,album,disc,track,path" -- or nil
O.config.restore_session = true -- volume, shuffle/repeat, last track + position
O.window.set_fps(60, 10) -- fps while interacting, fps when idle
```

`O.paths` contains `config`, `data` (playlists, session) `cache` (tag
cache), `music` and `home`.
