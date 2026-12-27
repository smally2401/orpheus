---@diagnostic disable-next-line: undefined-global
local O = orpheus
local ui = O.ui
local util = O.util
local P = O.playlist
local lib = O.library
local player = O.player

O.config.autoscan = false
O.config.restore_session = false
O.player.volume(0)

local tests, failed, passed = {}, 0, 0
local function test(name, fn)
	tests[#tests + 1] = { name = name, fn = fn }
end

local co
local function resume()
	local ok, err = coroutine.resume(co)
	if not ok then
		io.stderr:write("runner crashed: ", tostring(err), "\n")
		O.quit(2)
	end
end

local function wait(s)
	O.after(s or 0, resume)
	coroutine.yield()
end

local function wait_until(pred, timeout)
	local t0 = O.time()
	while not pred() do
		if O.time() - t0 > (timeout or 5) then
			error("timed out waiting", 2)
		end
		wait(0.01)
	end
end

local function frames(n)
	for _ = 1, n or 2 do
		wait(0.02)
	end
end


local function eq(a, b, msg)
	if a ~= b then
		error(string.format("%s: expected %s, got %s", msg or "eq", tostring(b), tostring(a)), 2)
	end
end

local function ok(v, msg)
	if not v then
		error((msg or "assertion failed"), 2)
	end
end

local function near(a, b, eps, msg)
	if math.abs(a - b) > (eps or 0.05) then
		error(string.format("%s: expected ~%s, got %s", msg or "neaar", tostring(b), tostring(a)), 2)
	end
end

local tmp = O.paths.cache .. "/test-media"
O.fs.mkdir(tmp)

local function wav(path, secs, info)
	local rate = 8000
	local data = string.rep("\0\0", math.floor(rate * secs))
	local list = ""
	if info then
		local sub = { "INFO" }
		for _, kv in ipairs(info) do
			local v = kv[2] .. "\0"
			sub[#sub + 1] = kv[1] .. string.pack("<I4", #v) .. v .. ((#v % 2 == 1) and "\0" or "")
		end
		local s = table.concat(sub)
		list = "LIST" .. string.pack("<I4", #s) .. s
	end
	local fmt = "fmt " .. string.pack("<I4I2I2I4I4I2I2", 16, 1, 1, rate, rate * 2, 2, 16)
	local body = "WAVE" .. fmt .. list .. "data" .. string.pack("<I4", #data) .. data
	assert(util.write_file(path, "RIFF" .. string.pack("<I4", #body) .. body))
	return path
end

local function syncsafe(n)
	return string.char((n >> 21) & 0x7f, (n >> 14) & 0x7f, (n >> 7) & 0x7f, n & 0x7f)
end

local function utf16le(s)
	local out = { "\xFF\xFE" }
	for _, cp in utf8.codes(s) do
		out[#out + 1] = string.pack("<I2", cp)
	end
	return table.concat(out) .. "\0\0"
end

local function id3_file(path, ver, frames)
	local body = {}
	for _, f in ipairs(frames) do
		local size = ver == 4 and syncsafe(#f[2]) or string.pack(">I4", #f[2])
		body[#body + 1] = f[1] .. size .. "\0\0" .. f[2]
	end
	local b = table.concat(body) .. string.rep("\0", 32)
	assert(util.write_file(path, "ID3" .. string.char(ver, 0, 0) .. syncsafe(#b) .. b .. string.rep("\0", 256)))
	return path
end

test("util helpers", function()
	eq(util.format_time(0), "0:00")
	eq(util.format_time(61.4), "1:01")
	eq(util.format_time(3725), "1:02:05")
	eq(util.format_time(nil), "--:--")
	eq(table.concat(util.split("a,b,,c", ","), "|"), "a|b||c")
	eq(util.url_encode("a b&c"), "a%20b%26c")
	eq(util.basename("/x/y/z.mp3"), "z.mp3")
	eq(util.dirname("/x/y/z.mp3"), "/x/y")
	eq(util.extension("/x/Y.FLAC"), "flac")
end)

test("serialize round trip", function()
	local v = {
		1,
		2,
		"three",
		nested = {
			a = true,
			["key with space"] = 1.5,
		},
		q = "quote\"\n",
	}
	local path = tmp .. "/ser.lua"
	assert(util.save(path, v))
	local r = util.load(path)
	eq(r[3], "three")
	eq(r.nested["key with space"], 1.5)
	eq(r.q, "quote\"\n")
	eq(r.nested.a, true)
end)

test("checksum and clocks", function()
	eq(O.checksum("abc"), "900150983cd24fb0d6963f7d28e17f72")
	eq(O.checksum("abc", "sha1"), "a9993e364706816aba3e25717850c26c9cd0d89d")
	ok(O.time() > 0 and O.unix_time() > 1.6e9)
end)

test("events and timers", function()
	local got = {}
	local fn = O.on("test_event", function(a)
		got[#got + 1] = a
	end)
	O.on("test_event", function()
		return true
	end)
	O.on("test_event", function()
		got[#got + 1] = "not reached"
	end)
	eq(O.emit("test_event", 7), true)
	eq(#got, 1)
	O.off("test_event", fn)
	local fired, every = 0, 0
	O.after(0.05, function()
		fired = fired + 1
	end)
	local t = O.every(0.02, function()
		every = every + 1
	end)
	local c = O.after(0.01, function()
		error("cancelled timer ran")
	end)
	O.cancel(c)
	wait(0.15)
	O.cancel(t)
	eq(fired, 1, "after")
	ok(every >= 3, "every fired " .. every)
end)

test("listener errors are contained", function()
	local errs = {}
	local h = O.on("error", function(m)
		errs[#errs + 1] = m
	end)
	O.on("boom", function()
		error("kaboom")
	end)
	O.emit("boom")
	O.off("error", h)
	ok(errs[1] and errs[1]:find("kaboom"), "error reported")
end)

test("fs scan/list/stat", function()
	local d = tmp .. "/scan"
	O.fs.mkdir(d .. "/sub/deeper")
	util.write_file(d .. "/a.mp3", "x")
	util.write_file(d .. "/b.TXT", "x")
	util.write_file(d .. "/sub/deeper/c.FLAC", "x")
	util.write_file(d .. "/.hidden.mp3", "x")
	local files = O.fs.scan(d, { "mp3", ".flac" })
	eq(#files, 2)
	eq(files[1], d .. "/a.mp3")
	eq(files[2], d .. "/sub/deeper/c.FLAC")
	local l = O.fs.list(d)
	ok(#l >= 3)
	local st = O.fs.stat(d .. "/a.mp3")
	eq(st.size, 1)
	eq(st.dir, false)
	eq(O.fs.stat(d .. "/nope"), nil)
end)

test("spawn captures output and status", function()
	local out, status, err
	assert(O.spawn({ "sh", "-c", "cat; echo err >&2; exit 3" }, { stdin = "hello" }, function(o, e, s)
		out, err, status = o, e, s
	end))
	wait_until(function()
		return status ~= nil
	end)
	eq(out, "hello")
	eq(err, "err\n")
	eq(status, 3)
	local r, msg = O.spawn({ "/nonexistent/binary" })
	eq(r, nil)
	ok(msg and #msg > 0)
end)

test("tags: wav LIST INFO + duration", function()
	local p = wav(tmp .. "/info.wav", 1.5, {
		{ "INAM", "Wav Title" },
		{ "IART", "Wav Artist" },
		{ "ITRK", "7" },
	})
	local t = O.tags(p)
	eq(t.title, "Wav Title")
	eq(t.artist, "Wav Artist")
	eq(t.tracknumber, "7")
	near(tonumber(t.duration), 1.5, 0.01)
end)

test("tags: ID3v2.3 UTF-16 and Latin-1", function()
	local p = id3_file(tmp .. "/v23.mp3", 3, {
		{ "TIT2", "\1" .. utf16le("Héllo 日本") },
		{ "TPE1", "\0Art\xe9" },
		{ "TRCK", "\0" .. "3/12" },
	})
	local t = O.tags(p)
	eq(t.title, "Héllo 日本")
	eq(t.artist, "Arté")
	eq(t.tracknumber, "3/12")
end)

test("tags; ID3v2.4 UTF-8 multi-value and TXXX", function()
	local p = id3_file(tmp .. "v24.mp3", 4, {
		{ "TPE1", "\3A\0B\0" },
		{ "TALB", "\3Album\0" },
		{ "TXXX", "\3MyKey\0value" },
	})
	local t = O.tags(p)
	eq(t.artist, "A; B")
	eq(t.album, "Album")
	eq(t.mykey, "value")
end)

test("tags: missing file", function()
	eq(O.tags(tmp .. "/does-not-exist.mp3"), nil)
end)

local have_audio = false
test("audio load/play/seek", function()
	local p = wav(tmp .. "/play.wav", 2)
	local r, err = O.audio.load(p)
	if not r then
		print("  (skipped: " .. tostring(err) .. ")")
		return
	end
	have_audio = true
	near(O.audio.duration(), 2, 0.01, "duration")
	eq(O.audio.state(), "stopped")
	O.audio.play()
	eq(O.audio.state(), "playing")
	ok(O.audio.seek(1.0))
	wait(0.1)
	ok(O.audio.position() >= 0.9, "position after seek " .. O.audio.position())
	O.audio.pause()
	eq(O.audio.state(), "paused")
	O.audio.stop()
	eq(O.audio.state(), "stopped")
	near(O.audio.position(), 0, 0.01)
	eq(O.audio.load(tmp .. "/info.wav.missing"), nil)
end)

local libdir = tmp .. "/lib"
test("library scan", function()
	O.fs.mkdir(libdir)
	wav(libdir .. "/1.wav", 0.6, {
		{ "INAM", "Charlie" },
		{ "IART", "Zed" },
		{ "ITRK", "2" },
		{ "ICRD", "2001-05-01" },
	})
	wav(libdir .. "/2.wav", 0.6, {
		{ "INAM", "alpha" },
		{ "IART", "Zed" },
		{ "ITRK", "1" },
		{ "ICRD", "1999" },
	})
	wav(libdir .. "/3.wav", 0.6, {
		{ "INAM", "Bravo" },
		{ "IART", "Abe" },
		{ "ITRK", "10" },
	})
	local done = false
	lib.scan(libdir, function()
		done = true
	end)
	wait_until(function()
		return done
	end)
	eq(#lib.tracks, 3)
	local t = lib.get(libdir .. "/1.wav")
	eq(t.title, "Charlie")
	eq(t.track, 2)
	eq(t.year, 2001)
	near(t.duration, 0.6, 0.01)
	eq(lib.tracks[1].artist, "Abe")
	eq(#lib.search("zed charl"), 1)
	eq(#lib.search("ZED"), 2)
end)

test("playlist sort is stable and supports descending keys", function()
	local pl = P.new("tmp", {
		tracks = { table.unpack(lib.tracks) },
	})
	pl:sort("title")
	eq(pl.tracks[1].title, "alpha")
	eq(pl.tracks[3].title, "Charlie")
	pl:sort("-track")
	eq(pl.tracks[1].track, 10)
	pl:sort("artist")
	eq(pl.tracks[2].track, 2)
	eq(pl.tracks[3].track, 1)
	pl:sort(function(a, b)
		return a.path > b.path
	end)
	eq(pl.tracks[1].path, libdir .. "/3.wav")
end)

test("playlist editing and persistence", function()
	local before = #P.all()
	local pl = P.create("Test List")
	eq(pl:add(lib.tracks), 3)
	eq(pl:add(lib.tracks[1], nil, { unique = true }), 0)
	pl:move(1, 3)
	eq(pl.tracks[3], lib.tracks[1])
	pl:remove(lib.tracks[1])
	eq(#pl.tracks, 2)
	pl:save()
	local again = P.read_m3u(O.paths.data .. "/playlists/Test List.m3u")
	eq(#again.tracks, 2)
	eq(again.tracks[1], pl.tracks[1], "tracks resolve to the same objects")
	ok(P.rename("Test List", "Renamed"))
	eq(P.get("Test List"), nil)
	ok(util.exists(O.paths.data .. "/playlists/Renamed.m3u"))
	P.delete("Renamed")
	ok(not util.exists(O.paths.data .. "/playlists/Renamed.m3u"))
	eq(#P.all(), before)
end)

test("player queue navigation", function()
	if not have_audio then
		return print("  (skipped: no audio)")
	end
	local pl = P.new("q", { tracks = { table.unpack(lib.tracks) } })
	local changes = 0
	local h = O.on("track_changed", function()
		changes = changes + 1
	end)
	ok(player.play(pl, 1))
	eq(player.current, pl.tracks[1])
	eq(player.state(), "playing")
	player.next()
	eq(player.index, 2)
	player.prev()
	eq(player.index, 1)
	player.repeat_mode = "all"
	player.play(pl, 3)
	player.next()
	eq(player.index, 1, "repeat all wraps")
	player.repeat_mode = "one"
	O._event("track_end")
	eq(player.index, 1, "repeat one")
	player.repeat_mode = "off"
	player.play(pl, 3)
	O._event("track_end")
	eq(player.state(), "stopped", "stops at end")
	player.play(pl, 1)
	local cur = player.current
	pl:sort("-title")
	player.next()
	eq(player.index, pl:index_of(cur) + 1)
	local now = player.now()
	eq(now.title, player.current.title)
	ok(now.started_at > 0)
	player.toggle()
	eq(player.state(), "paused")
	player.stop()
	O.off("track_changed", h)
	ok(changes >= 6)
end)

test("track_end advances via the real audio thread", function()
	if not have_audio then
		return print("  (skipped: no audio)")
	end
	local pl = P.new("q2", {
		tracks = {
			lib.tracks[1],
			lib.tracks[2]
		}
	})
	player.play(pl, 1)
	wait_until(function()
		return player.index == 2
	end, 3)
	player.stop()
end)

test("default widgets exist", function()
	local widgets = {
		"now_playing",
		"status",
		"tracklist",
		"controls",
		"prev",
		"play",
		"next",
		"seek",
		"time",
		"volume",
	}
	for _, id in ipairs(widgets) do
		ok(ui.get(id), "missing widget " .. id)
	end
end)

test("layout rules", function()
	local W = ui.Widget
	local function L(props, pw, ph)
		return W(props):layout(pw or 200, ph or 100)
	end
	local x, y, w, h = L { x = 10, y = 5, w = 50, h = 20 }
	eq(x .. "," .. y .. "," .. w .. "," .. h, "10,5,50,20")
	x, _, w = L { x = 10, w = -10 }
	eq(x .. "," .. w, "10,180", "stretch")
	x, _, w = L { x = -10, w = 50 }
	eq(x .. "," .. w, "140,50", "right anchor")
	x, y, w, h = L { x = "25%", y = "100%-30", w = "50%+4", h = 30 }
	eq(x .. "," .. y .. "," .. w .. "," .. h, "50,70,104,30", "percent")
	x = L { x = function(_, pw)
		return pw / 4
	end, w = 10 }
	eq(x, 50, "function")
end)

test("widget events: click, hover, bubbling, keys", function()
	local saved = {}
	for i, c in ipairs(ui.root.children) do
		saved[i] = c
	end
	ui.clear()
	local clicks, parent_wheel, bound = 0, 0, 0
	local box = ui.add(ui.Box {
		id = "t_box",
		x = 10,
		y = 10,
		w = 300,
		h = 200,
		on_wheel = function()
			parent_wheel = parent_wheel + 1
		end,
		children = {
			ui.Button {
				id = "t_btn",
				x = 10,
				y = 10,
				w = 100,
				h = 30,
				text = "Hit",
				action = function()
					clicks = clicks + 1
				end,
			},
			ui.TextInput {
				id = "t_input",
				x = 10,
				y = 50,
				w = 200,
				h = 30,
			},
			ui.List {
				id = "t_list",
				x = 10,
				y = 90,
				w = 200,
				h = 100,
				items = { "a", "b", "c", "d" },
			},
		}
	})
	ok(ui.get("t_btn") and ui.get("t_btn").parent == box)
	frames(2)
	local btn = ui.get("t_btn")
	eq(btn.ax, 20)
	O._event("mouse_move", 30, 30)
	eq(ui.hover, btn)
	O._event("mouse_down", 30, 30, 1, 1)
	O._event("mouse_up", 30, 30, 1, 1)
	eq(clicks, 1)
	O._event("mouse_down", 30, 30, 1, 1)
	O._event("mouse_up", 290, 190, 1, 1)
	eq(clicks, 1)
	O._event("wheel", 0, 1, 30, 30)
	eq(parent_wheel, 1)
	local input = ui.get("t_input")
	O._event("mouse_down", 40, 70, 1, 1)
	O._event("mouse_up", 40, 70, 1, 1)
	eq(ui.focus, input)
	ui.bind("x", function()
		bound = bound + 1
	end)
	O._event("key_down", "x", "", false)
	O._event("text_input", "x")
	O._event("text_input", "日")
	eq(input.text, "x日")
	eq(bound, 0, "typing must not trigger bindings")
	O._event("key_down", "backspace", "", false)
	eq(input.text, "x")
	O._event("key_down", "escape", "", false)
	eq(ui.focus, nil)
	O._event("key_down", "x", "", false)
	eq(bound, 1)
	ui.unbind("x")
	local list = ui.get("t_list")
	frames(1)
	O._event("mouse_down", 40, 110, 1, 1)
	O._event("mouse_up", 40, 110, 1, 1)
	eq(ui.focus, list)
	eq(list:selected_items()[1], "a")
	O._event("key_down", "down", "", false)
	O._event("key_down", "down", "shift", false)
	eq(#list:selected_items(), 2)
	eq(list:selected_items()[2], "c")
	local activated
	list.on_activate = function(_, it)
		activated = it
	end
	O._event("key_down", "return", "", false)
	eq(activated, "c")
	list.filter = function(it)
		return it ~= "a"
	end
	eq(#list:rows(), 3)
	local picked
	ui.popup({ {
		text = "One",
		action = function()
			picked = 1
		end,
	} }, 100, 100)
	frames(1)
	eq(#ui.overlays, 1)
	O._event("key_down", "escape", "", false);
	eq(#ui.overlays, 0)
	local m = ui.popup({ {
		text = "One",
		action = function()
			picked = 1
		end,
	} }, 100, 100)
	frames(1)
	O._event("mouse_down", m.ax + 10, m.ay + 5, 1, 1)
	O._event("mouse_up", m.ax + 10, m.ay + 5, 1, 1)
	eq(picked, 1)
	eq(#ui.overlays, 0)
	box:remove()
	eq(ui.get("t_btn"), nil)
	for _, c in ipairs(saved) do
		ui.add(c)
	end
	ok(ui.get("tracklist"))
end)

test("gfx primitives and fonts", function()
	ok(not pcall(O.gfx.rect, 0, 0, 1, 1, "#zzz"), "bad color rejected")
	ok(pcall(O.gfx.rect, 0, 0, 1, 1, { 255, 0, 0, 128 }))
	local w, h = O.gfx.measure("Hello")
	ok(w > 10 and h > 5, "measure")
	local f = O.gfx.font("monospace", 20)
	ok(f, "fontconfig lookup")
	ok(f:height() >= 20)
	local fit = O.gfx.fit("a very long string that will not fit", 60)
	ok(#fit < 30 and fit:find("\u{2026}"), "ellipsis")
	eq(O.gfx.fit("ok", 500), "ok")
	local a, err = O.gfx.font("/nonexistent.ttf", 12)
	ok(a == nil and err)
	eq(O.gfx.cover(tmp .. "/info.wav"), nil)
end)

co = coroutine.create(function()
	wait(0.05)
	for _, t in ipairs(tests) do
		local okk, err = xpcall(t.fn, debug.traceback)
		if okk then
			passed = passed + 1
			print("ok   " .. t.name)
		else
			failed = failed + 1
			print("FAIL " .. t.name .. "\n     " .. tostring(err):gsub("\n", "\n     "))
		end
	end
	print(string.format("\n%d passed, %d failed", passed, failed))
	O.audio.unload()
	O.quit(failed == 0 and 0 or 1)
end)

O.on("ready", resume)
