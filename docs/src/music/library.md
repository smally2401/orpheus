# Library, Tracks & Tags

```lua
O.library.tracks -- every track in the library
O.library.scan(path_or_list, done_fn) -- add files/dirs (incremental, non-blocking)
O.library.rescan() -- prune missing files, rescan music_dirs
O.library.get(path) -- Track for a file (reads tags)
O.library.search("words") -- tracks matching every word
O.library.matcher("words") -- predicate, e.g. for List.filter
```

Track fields: `path`, `filename`, `dir`, `ext`, `title`, `artist`, `album`,
`albumartist`, `genre`, `date`, `year`, `track`, `disc`, `duration`, and
`tags` (every raw tag, lowercase keys, e.g. `t.tags["musicbrainz_trackid"]`).
`t:display()` returns "Artist — Title".

`O.tags(path)` returns the raw tag table for any file.
