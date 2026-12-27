---@diagnostic disable-next-line: undefined-global
local O = orpheus
local ui = O.ui
local theme = O.theme
local gfx = O.gfx

O.config.music_dirs = { O.paths.music }

theme.bg = "#16171d"
theme.panel = "#1d1e26"
theme.accent = "#e0a458"
theme.playing = "#f0c27b"
theme.selection = "#3b3426"
theme.border = "#2e303b"
theme.border_width = 1

local font = gfx.font("sans-serif", 15)
if font then
	theme.font = font
end

require("sidebar")
require("search")
require("cover")

ui.get("controls"):add(ui.Label {
	id = "clock",
	x = -320,
	y = 12,
	w = 60,
	h = 32,
	fg = function()
		return theme.dim
	end,
	text = function()
		return os.date("%H:%M")
	end,
})
ui.get("seek").w = -390

ui.bind("ctrl+s", function()
	O.player.set_shuffle(not O.player.shuffle)
end)
ui.bind("ctrl+r", O.player.cycle_repeat)
ui.bind("f11", function()
	O.window.fullscreen(not O.window.fullscreen())
end)

O.on("track_changed", function(t)
	O.log("now playing:", t:display())
end)
