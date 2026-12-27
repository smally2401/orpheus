---@diagnostic disable-next-line: undefined-global
local O = orpheus
local ui = O.ui
local gfx = O.gfx
local theme = O.theme

local M = {
	size = 200,
	names = {
		"cover",
		"folder",
		"front",
		"album",
		"Cover",
		"Folder",
		"Front",
	},
}

local cache = { path = nil, image = nil }

local function find_cover(track)
	local img = gfx.cover(track.path)
	if img then
		return img
	end
	for _, n in ipairs(M.names) do
		for _, ext in ipairs({ "jpg", "jpeg", "png" }) do
			local p = track.dir .. "/" .. n .. "." .. ext
			if O.util.exists(p) then
				return gfx.image(p)
			end
		end
	end
end

function M.current_image()
	local t = O.player.current
	if not t then
		return nil
	end
	if cache.path ~= t.path then
		cache.path = t.path
		cache.image = find_cover(t)
	end
	return cache.image
end

local sidebar = ui.get("playlists")
if sidebar then
	sidebar.h = -64 - 46 - M.size - 8
end
local newbtn = ui.get("new_playlist")
if newbtn then
	newbtn.y = "100%-" .. (102 + M.size + 8)
end

ui.add(ui.Image {
	id = "cover",
	x = 10,
	y = "100%-" .. (64 + M.size),
	w = M.size,
	h = M.size,
	bg = function()
		return theme.panel
	end,
	image = M.current_image,
	placeholder = function(_, x, y, w, h)
		ui.draw_text("no cover", x, y, w, h, theme.dim, nil, "center", 0)
	end,
	on_click = function()
		local img = M.current_image()
		if img then
			O.log("cover size:", img:size())
		end
	end
})

return M
