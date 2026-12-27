---@diagnostic disable-next-line: undefined-global
local O = orpheus
local ui = O.ui

local list = ui.get("tracklist")

local box = ui.add(ui.TextInput {
	id = "search",
	x = -10,
	y = 6,
	w = 260,
	h = 28,
	placeholder = "Search (ctrl+f)",
	on_change = function(_, text)
		list.filter = text ~= "" and O.library.matcher(text) or nil
		list.scroll = 0
	end,
	on_submit = function()
		local rows = list:rows()
		if rows[1] then
			O.player.play(O.view, O.view:index_of(rows[1]))
		end
	end,
})

local status = ui.get("status")
if status then
	status.x = -280
end

ui.bind("ctrl+f", function()
	ui.set_focus(box)
end)

O.on("view_changed", function()
	box:set_text("")
end)
