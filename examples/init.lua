-- Example ~/.config/orpheus/init.lua
-- Copy this directory's *.lua files into ~/.config/orpheus/ to use it.

---@diagnostic disable-next-line: undefined-global
local O = orpheus
local ui = O.ui
local theme = O.theme
local gfx = O.gfx

O.config.music_dirs = { O.paths.music }

-- Colors are "#rgb", "#rrggbb", "#rrggbbaa" or {r, g, b[, a]} (0-255).
theme.bg = "#16171d"
theme.panel = "#1d1e26"
theme.accent = "#e0a458"
theme.playing = "#f0c27b"
theme.selection = "#3b3426"
theme.border = "#2e303b"
theme.border_width = 1

-- Any fontconfig pattern or font file path works.
local font = gfx.font("sans-serif", 15)
if font then
	theme.font = font
end

-- Restyle a single default widget.
ui.get("now_playing").fg = theme.accent
ui.get("controls").bg = "#111217"
ui.get("seek").fill = "#e0a458"
ui.get("controls").border_width = 0

require("sidebar") -- playlists, add to playlist, sort buttons, context menu
require("search")  -- ctrl+f search box
require("cover")   -- album art under the sidebar

-- A brand new widget: a clock in the control bar.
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

-- Keybindings: modifiers are written ctrl+alt+shift+super, keys lowercase.
ui.bind("ctrl+s", function()
	O.player.set_shuffle(not O.player.shuffle)
end)
ui.bind("ctrl+r", O.player.cycle_repeat)
ui.bind("f11", function()
	O.window.fullscreen(not O.window.fullscreen())
end)

-- Anything can react to app state, e.g. log every track change:
O.on("track_changed", function(t)
	O.log("now playing:", t:display())
end)
