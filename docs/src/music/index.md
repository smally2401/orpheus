# Music & Playback

Everything related to your songs lives across three modules: `orpheus.library`
(scanning, caching. and searching tracks), `orpheus.playlist` (grouping and
sorting them), and `orpheus.player` (playing them back and remembering your
session).

At the center of the UI is `orpheus.view`, which points to whichever playlist
the default tracklist is currently displaying (`orpheus.library.all` by
default). Calling `orpheus.show(playlist)` swaps it out, invalidates the list
cache, and emits `view_changed` so you can switch between your library and
saved playlists in a single line.

## In this section

- **[Library, Tracks & Tags](library.md)** - background scanning, the tag cache, searching, and the `Track` table.
- **[Playlists & Sorting](playlists.md)** - creating, saving, filtering, and sorting `.m3u` playlists (plus temporary queues).
- **[Player & Session State](player.md)** - playback controls, shuffle/repeat modes, `player.now()`, and saving/restoring your session.
