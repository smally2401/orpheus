# The Config File & Startup Order

orpheus runs `~/.config/orpheus/init.lua` (`$XDG_CONFIG_HOME/orpheus/init.lua`)
at startup. To use a different file, pass `--config FILE`. That directory is
also on Lua's `package.path`, so `require("mything")` loads
`~/.config/orpheus/mything.lua`.

Startup order:

1. The runtime loads (`orpheus.ui`, `orpheus.player`, ...) and saved playlists are read.
2. The default GUI is built.
3. **Your `init.lua` runs**, so it can restyle, move, remove or replace any default widget.
4. The last session is restored and the music directories are scanned.
5. The `ready` event fires.

`examples/` contains a complete config: playlist sidebar, add to playlist and
sort buttons, search, album art and a clock. To try it:

```sh
mkdir -p ~/.config/orpheus && cp examples/*.lua ~/.config/orpheus/
```

Errors in your config are printed to stderr and shown as a red toast. The
default GUI keeps working.

Everything lives in the global table `orpheus`. A config usually starts with:

```lua
local O = orpheus
local ui = O.ui
local theme = O.theme
local player = O.player
```
