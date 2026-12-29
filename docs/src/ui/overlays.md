# Overlays (Popups, Prompts & Toasts)

```lua
ui.popup({
	{
		text = "Play",
		action = fn,
	},
	"-",
	{
		text = "Delete",
		action = fn2,
		disabled = false,
		checked = true,
	},
}, x, y)
ui.prompt("Playlist name", "default", function(text)
	-- ...
end)
ui.notify("Saved!", 3) -- toast; (text, seconds, color)
ui.open(widget) / ui.close(widget) -- your own overlays (modal unless modal = false)
```
