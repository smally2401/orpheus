# Player & Session State

```lua
player.play() -- resume
player.play(playlist, index) -- play a playlist from index
player.play(track)
player.pause() player.toggle() player.stop() player.next() player.prev()
player.seek(seconds) player.seek_by(delta)
player.volume([0..1]) -- get / set
player.set_shuffle(bool) player.cycle_repeat() -- repeat_mode: off | all | one
player.state() -- "playing" | "paused" | "stopped"
player.position() player.duration()
player.current player.queue player.index player.shuffle player.repeat_mode

player.now() -- snapshot for scripts:
-- { track, path, title, artist, album, albumartist, tracknumber,
--   duration, position, state, started_at (unix time), queue, index }
```

Poll the state from a timer, or react to events:

```lua
O.every(5, function()
	local now = player.now()
	if now then
		O.util.write_file("/tmp/np.txt", now.artist .. " - " .. now.title)
	end
end)
```
