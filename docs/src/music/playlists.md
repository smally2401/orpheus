# Playlists & Sorting

`O.playlist` (alias `P` below) manages named playlists. They are stored as
M3U files in `~/.local/share/orpheus/playlists/` and saved automatically
after every change. The library itself is the playlist `O.library.all`.
`O.view` is the playlist the main list is showing, change it with
`O.show(pl)`.

```lua
local P = O.playlist
local fav = P.create("Favorites")-- or P.get("Favorites")
fav:add(ui.get("tracklist"):selected_items(), nil, { unique = true })
fav:remove(track_or_index_or_list)
fav:move(from, to)
fav:clear() fav:shuffle() fav:len() fav:index_of(t)
P.rename("Favorites", "Loved") P.delete("Loved") P.all()
O.show(fav)
```

Sort specs are comma-separated keys, where `-` means descending. Sorting is
stable, case-insensitive and compares numbers numerically:

```lua
O.view:sort("albumartist,year,album,disc,track")
O.view:sort("-year")
O.view:sort(function(a, b)
	return a.duration < b.duration
end)
P.sort_keys.length = function(t)
	return t.duration or 0
end
O.view:sort("-length")
```

Sort keys are the track fields below, plus `albumartist` (fall backs to
`artist`) and `random`.

A sort button is a regular widget:

```lua
ui.add(ui.Button {
	x = 10,
	y = 6,
	w = 70,
	h = 28,
	text = "By year",
	action = function()
		O.view:sort("-year,album,track")
	end
})
```
