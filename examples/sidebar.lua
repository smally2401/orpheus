---@diagnostic disable-next-line: undefined-global
local O = orpheus
local ui, P, player, theme = O.ui, O.playlist, O.player, O.theme

local M = { width = 200 }

local tracklist = ui.get("tracklist")
tracklist.x = M.width + 20
tracklist.y = 76

local function lists()
	local out = { O.library.all }
	for _, pl in ipairs(P.all()) do
		out[#out + 1] = pl
	end
	return out
end

local sidebar = ui.add(ui.List {
	id = "playlists",
	x = 10,
	y = 40,
	w = M.width,
	h = -64 - 46,
	items = lists,
	columns = { {
		get = function(pl)
			return pl.name .. "  (" .. #pl.tracks .. ")"
		end,
	} },
	row_fg = function(_, pl)
		if pl == player.queue and player.state() == "playing" then
			return theme.playing
		end
	end,
	on_select = function(_, pl)
		O.show(pl)
	end,
	on_activate = function(_, pl)
		player.play(pl, 1)
	end,
	on_item_menu = function(_, pl)
		if pl == O.library.all then
			ui.popup({ {
				text = "Rescan library",
				action = function()
					O.library.rescan()
				end,
			} })
		end
		ui.popup({
			{
				text = "Play",
				action = function()
					player.play(pl, 1)
				end,
			},
			{
				text = "Rename\u{2026}",
				action = function()
					ui.prompt("Rename playlist", pl.name, function(name)
						P.rename(pl.name, name)
					end)
				end,
			},
			"-",
			{
				text = "Delete",
				action = function()
					if O.view == pl then
						O.show(O.library.all)
					end
					P.delete(pl.name)
				end,
			}
		})
	end,
})

O.on("view_changed", function(pl)
	sidebar.selection = { [pl] = true }
end)
sidebar.selection = { [O.view] = true }

ui.add(ui.Button {
	id = "new_playlist",
	x = 10,
	y = "100%-102",
	w = M.width,
	h = 30,
	text = "+ New Playlist",
	action = function()
		ui.prompt("New playlist", "", function(name)
			local pl = P.create(name, tracklist:selected_items())
			O.show(pl)
		end)
	end,
})

local function add_menu(tracks)
	local items = {}
	for _, pl in ipairs(P.all()) do
		if pl ~= O.view then
			items[#items + 1] = {
				text = pl.name,
				action = function()
					local n = pl:add(tracks, nil, { unique = true })
					ui.notify(string.format("Added %d track(s) to %s", n, pl.name))
				end,
			}
		end
	end
	if #items > 0 then
		items[#items + 1] = "-"
	end
	items[#items + 1] = {
		text = "New playlist\u{2026}",
		action = function()
			ui.prompt("New playlist", "", function(name)
				P.create(name, tracks)
			end)
		end,
	}
	return items
end

local toolbar = ui.add(ui.Box {
	id = "toolbar",
	x = M.width + 20,
	y = 40,
	w = -10,
	h = 30,
})
local bx = 0

local function tool(id, text, w, action, active)
	toolbar:add(ui.Button {
		id = id,
		x = bx,
		y = 0,
		w = w,
		h = 30,
		text = text,
		action = action,
		active = active
	})
	bx = bx + w + 4
end

tool("add_to", "Add to\u{2026}", 90, function(self)
	local sel = tracklist:selected_items()
	if #sel == 0 then
		return ui.notify("Select some tracks first")
	end
	ui.popup(add_menu(sel), self.ax, self.ay + self.ah)
end)

tool("remove", "Remove", 80, function()
	if O.view == O.library.all then
		return ui.notify("Cannot remove from the library view")
	end
	O.view:remove(tracklist:selected_items())
	tracklist.selection = {}
end)

bx = bx + 12
local function sorter(spec)
	return function()
		O.view:sort(spec)
	end
end

tool("sort_artist", "Artist", 64, sorter("albumartist,album,disc,track"))
tool("sort_album", "Album", 64, sorter("album,disc,track"))
tool("sort_title", "Title", 56, sorter("title"))
tool("sort_year", "Year", 56, sorter("-year,album,disc,track"))
tool("sort_random", "Mix", 50, function()
	O.view:shuffle()
end)

bx = bx + 12
tool("shuffle", "Shuffle", 70,
	function()
		player.set_shuffle(not player.shuffle)
	end,
	function()
		return player.shuffle
	end)
tool("repeat",
	function()
		return "Repeat: " .. player.repeat_mode
	end,
	100, player.cycle_repeat,
	function()
		return player.repeat_mode ~= "off"
	end)

tracklist.on_header_click = function(_, col)
	local key = col.key or (col.title == "#" and "track") or (col.title == "Time" and "duration")
	if not key then
		return
	end
	local spec = (O.view.sorted_by == key) and ("-" .. key) or key
	O.view:sort(spec)
end

tracklist.on_item_menu = function(self, item, index)
	local sel = self:selected_items()
	local items = {
		{
			text = "Play",
			action = function()
				player.play(O.view, index)
			end,
		},
		"-",
	}
	for _, it in ipairs(add_menu(sel)) do
		if type(it) == "table" then
			it.text = "Add to " .. it.text
		end
		items[#items + 1] = it
	end
	if O.view ~= O.library then
		items[#items + 1] = "-"
		items[#items + 1] = {
			text = "Remove from " .. O.view.name,
			action = function()
				O.view:remove(sel)
			end,
		}
	end
	items[#items + 1] = "-"
	items[#items + 1] = {
		text = "Copy path",
		action = function()
			O.window.clipboard(item.path)
		end,
	}
	ui.popup(items)
end

ui.bind("delete", function()
	ui.get("remove"):action()
end)

return M
