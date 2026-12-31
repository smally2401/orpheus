# Library, Tracks & Tags

`orpheus.library` manages your music colelction: scanning directories in the
background without freezing the UI, caching parsed tags between restarts, and searching across your tracks.

Every scanned song is represented as a **Track** table that holds its file path,
normalized metadata fields (`title`, `artist`, `album`, etc.), and the raw tag
table returned from C.

## Quick example

```lua
local O = orpheus
local lib = O.library

-- Run something once startup scanning finishes
O.on("library_scanned", function(count)
    O.log("Loaded", count, "tracks")
end)

-- Find matching tracks
local results = lib.search("pink floyd dark side")
for _, t in ipairs(results) do
    O.log(t:display(), t.year or "")
end

-- Or bind a matcher to a ui.List for live filtering
local list = O.ui.get("tracklist")
list.filter = lib.matcher("stevie wonder")
list:refresh()
```

> **Good to know:** Library scanning runs asynchronously in small per-frame
> chunks (controled by `O.config.scan_budget`), so `O.library.tracks` is still
> empty at the top level of `init.lua`. Listen for `"library_scanned"` if you
> need to inspect the full library at startup.

## Fields on orpheus.library

| field        | type                   | what it is                                                                                            |
| ------------ | ---------------------- | ----------------------------------------------------------------------------------------------------- |
| `all`        | `Playlist`             | The built-in `"Library"` playlist containing every track in the library.                              |
| `tracks`     | `Track[]`              | Direct alias for `library.all.tracks`.                                                                |
| `by_path`    | `table<string, Track>` | Lookup table of every loaded track keyed by file path (including tracks opened outside your library). |
| `scanning`   | `boolean`              | `true` while a scan is currently in progress.                                                         |
| `scan_done`  | `integer`              | Number of queued paths processed so far in the current scan.                                          |
| `scan_total` | `integer`              | Total number of paths queued in the current scan.                                                     |

## Functions

| signature                                            | what it does                                                                                                                                               |
| ---------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `library.get(path) -> Track`                         | Returns the cached `Track` for `path`, reading its tags (from cache or disk) if needed.                                                                    |
| `library.add(path, quiet?) -> Track`                 | Adds a track to the library and returns it. Pass `quiet = true` to skip emitting `playlist_changed`.                                                       |
| `library.remove(track)`                              | Removes `track` from the library (does not delete the file on disk).                                                                                       |
| `library.contains(track) -> boolean`                 | Returns `true` if `track` is currently in the library.                                                                                                     |
| `library.clear()`                                    | Removes all tracks from the library                                                                                                                        |
| `library.is_audio(path) -> boolean`                  | Checks if `path`'s extension is in `O.config.extensions` (case-insensitive).                                                                               |
| `library.scan(paths, done?)`                         | Queues a file path, directory path, or array of paths to scan incrementally. Calls `done()` when the queue finishes.                                       |
| `library.rescan(done?)`                              | Removes tracks whose files no longer exist, then scans `O.config.music_dirs` and prunes stale entries from the cache.                                      |
| `library.matcher(query) -> function(track): boolean` | Builds a case-insensitive substring matcher for all whitespace-separated words in `query` (searches `title`, `artist`, `album`, `albumartist`, and `genre` | .   |
| `library.search(query) -> Track[]`                   | Returns an array of library tracks matching `query`.                                                                                                       |
| `library.save_cache(prune?)`                         | Writes the tag cache to `<cache>/library.lua` if dirty (or of `prune = true`, dropping entries no longer in `by_path`).                                    |
| `library.make_track(path, raw?) -> Track`            | Constructs a `Track` object from a file path and an optional raw tag table.                                                                                |

## The Track object

Every track returned by `library` has these fields:

| field         | type                 | what it is                                                  |
| ------------- | -------------------- | ----------------------------------------------------------- |
| `path`        | `string`             | File path on disk.                                          |
| `filename`    | `string`             | File name without its directory.                            |
| `dir`         | `string`             | Parent directory path.                                      |
| `ext`         | `string`             | Lowecased file extension (without the dot).                 |
| `title`       | `string`             | Tag title, falling back to the filename without extension.  |
| `artist`      | `string?`            | Artist tag, if present.                                     |
| `album`       | `string?`            | Album tag, if present.                                      |
| `albumartist` | `string?`            | Reads `albumartist`, `album artist`, or `album_artist`.     |
| `genre`       | `string?`            | Genre tag, if present.                                      |
| `date`        | `string?`            | Raw `date` or `year` tag string.                            |
| `year`        | `integer?`           | First 4-digit year parsed from `date`.                      |
| `track`       | `integer?`           | Leading integer parsed from `tracknumber` or `track`.       |
| `disc`        | `integer?`           | Leading integer parsed from `discnumber` or `disc`          |
| `duration`    | `number?`            | Duration in seconds (updated from the decoder when played). |
| `tags`        | `table<string, any>` | Raw tag dictionary returned by `O.tags(path)`.              |

**Method:** `track:display() -> string` returns `"<artist> — <title>"` when
`artist` is set, or just `title` otherwise.
