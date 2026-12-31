# Playlists & Sorting

`orpheus.playlist` handles both your **saved `.m3u` playlists** (stored in
`<data>/playlists/`) and **temporary playlists** (like `orpheus.library.all`,
filtered views, or one-off queues).

Whenever a persistent playlist changes, orpheus automatucally debounces saving
by 0.5 seconds (and flushes any pending saves on exit), so editing tracks in a
loop won't hammer your disk.

## Quick example

```lua
local O = orpheus
local P = O.playlist

-- Create a saved playlist and add tracks
local favs = P.create("Favorites")
favs:add(O.library.search("stevie wonder"), nil, { unique = true })

-- Sort by album (ascending), then year (descending), then track number
favs:sort("album,-year,track")

-- Switch the default tracklist to show it
O.show(favs)

-- Or create a temporary filtered view without saving it to disk
local rock = O.library.all:filter(function(t)
    return t.genre == "Rock"
end, "Rock")
O.show(rock)
```

## Managing saved playlists

These functions live on `orpheus.playlist`:

| signature                                     | what it does                                                                                                                        |
| --------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------- |
| `playlist.create(name, tracks?) -> Playlist`  | Creates and saves a persistent `.m3u` playlist (or returns the existing one if `name` is already taken). Emits `playlists_changed`. |
| `playlist.delete(name)`                       | Deletes the playlist, cancels any pending save, and removes its `.m3u` file from disk. Emits `playlists_changed`.                   |
| `playlist.rename(name, new) -> Playlist?`     | Renames a saved playlist and moves its `.m3u` file. Returns `nil` if `name` doesn't exist or `new` is already taken.                |
| `playlist.get(name) -> Playlist?`             | Returns the saved playlist with the given `name`, or `nil`.                                                                         |
| `playlist.all() -> Playlist[]`                | Returns an array of all saved playlists in `playlist.order`.                                                                        |
| `playlist.new(name, opts?) -> Playlist?`      |                                                                                                                                     |
| `playlist.read_m3u(path, name?) -> Playlist?` | Reads an `.m3u` or `.m3u8` file (resolving relative paths and skipping missing files) into a new playlist.                          |
| `playlist.load_all()`                         | Loads all `.m3u` / `.m3u8` files from `<data>/playlists/`.                                                                          |
| `playlist.save_all()`                         | Immediately flushes any pending debounced saves (automatically run on `quit`).                                                      |

You can also inspect `playlist.lists` (a `table<string, Playlist>` keyed by
name) and `playlist.order` (an array of saved playlist names).

> **Good to know:** When writing `.m3u` files, characters that are invalid in
> filenames (`\ / : * ? " < > |`) are replaced with `-`, while `pl.name` keeps
> the original display name.

## The Playlist object

Each playlist table has these fields:

| field        | type       | default | what it is                                                  |
| ------------ | ---------- | ------- | ----------------------------------------------------------- |
| `name`       | `string`   | \-\-\-  | Display name of the playlist                                |
| `tracks`     | `Track[]`  | `{}`    | Ordered array of `Track` objects.                           |
| `persistent` | `boolean`  | `false` | When `true`, changes are automatically saved as `.m3u`.     |
| `unique`     | `boolean?` | `nil`   | WHen `true`, `:add()` skips tracks already in the playlist. |
| `sorted_by`  | `string?`  | `nil`   | Last sort spec string passed to `:sort()`, if any.          |

## Methods

| signature                              | what it does                                                                                                                                                        |
| -------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `pl:len() -> integer`                  | Returns `#pl.tracks`.                                                                                                                                               |
| `pl:index_of(track) -> integer`        | Returns the 1-based index of `track`, or `nil` if not found.                                                                                                        |
| `pl:contains(track) -> boolean`        | Returns `true` if `track` is in the playlist.                                                                                                                       |
| `pl:add(what, pos?, opts?) -> integer` | Inserts a single `Track` or array of tracks at `pos` (defaults to the end). Pass `opts = { unique = true }` to skip duplicates. Returns the number of tracks added. |
| `pl:remove(what)`                      | Removes a track by numeric index, a single `Track`, or an array of tracks.                                                                                          |
| `pl:move(from, to)`                    | Moves the track at index `from` to index `to` (clamped to `1..len+1`).                                                                                              |
| `pl:clear()`                           | Removes all tracks from the playlist.                                                                                                                               |
| `pl:shuffle()`                         | Randomly shuffles `pl.tracks` in place.                                                                                                                             |
| `pl:filter(pred, name?) -> Playlist`   | Returns a **new** non-persistent playlist containing tracks where `pred(track)` is truthy.                                                                          |
| `pl:copy(name?) -> Playlist`           | Returns a **new** non-persistent copy of the playlist.                                                                                                              |
| `pl:sort(spec)`                        | Sorts `pl.tracks` in place (see below).                                                                                                                             |
| `pl:save()`                            | Writes the playlist immediately as `#EXTM3U` (only if `persistent = true`).                                                                                         |
| `pl:changed()`                         | Emits `playlist_changed(self)`, invalidates the UI cache, and schedules a debounced save if persistent.                                                             |

## Sorting

Sorting works on both playlists (`pl:sort(spec)`) and plain track arrays
(`playlist.sort_tracks(tracks, spec)`). It is **stable**, so tracks that tie
keep their previous order.

`spec` can be:

- A **comma-separated string** (e.g. `"albumartist,album,disc,track,path"`).
  Prefix any key with `-` to sort descending (e.g. `"-year,title"`).
- An **array of key strings** (e.g. `{ "-year", "artist }`).
- A **custom comparator function** `function(a, b) -> boolean`.

Strings are compared case-insensitively, numbers sort before strings, and
missing fields fall back to `""` (or `0` for `year`).

## Built-in sort keys

Any `Track` field works as a sort key (such as `title`, `album`, `disc`,
`track`, `duration`, or `path`). `playlist.sort_keys` also defines four
special keys:

| key           | behavior                          |
| ------------- | --------------------------------- |
| `artist`      | `t.artist or ""`                  |
| `albumartist` | `t.albumartist or t.artist or ""` |
| `year`        | `t.year or 0`                     |
| `random`      | `math.random()`                   |

You can add your own custom keys directly to `orpheus.playlist.sort_keys` if
you want reusable sort rules.

## Sorting helpers

- `playlist.comparator(spec) -> function(a, b): boolean`: builds a comparator
  function from a sort spec.
- `playlist.sort_tracks(tracks, spec) -> Track[]`: stably sorts an array
  of tracks in place and returns it.
