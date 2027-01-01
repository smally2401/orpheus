# The Config File & Startup Order

orpheus is configured in plain Lua. At startup, it looks for:

- **Linux**: `~/.config/orpheus/init.lua` (or `$XDG_CONFIG_HOME/orpheus/init.lua`)
- **Windows**: `%LOCALAPPDATA%\orpheus\init.lua`

You can override that path for testing with `--config FILE`:

```sh
orpheus --config test.lua
```

**Having basic Lua knowledge is basically required to write your own
configs.** The orpheus documentation will focus on the features it adds and
won't stop to explain features existing in the Lua language. You can still
try out the [existing examples](#try-the-bundled-examples) if you do not
wish to write your own configs.

## Splitting your config into modules

Your config directory (`orpheus.paths.config`) is automatically added to Lua's
`package.path` (both `?.lua` and `?/init.lua`). That means you can keep your
setup tidy by splitting features into separate files and loading them with
`require`:

```lua
-- ~/.config/orpheus/init.lua
local O = orpheus
local ui = O.ui
local theme = O.theme

theme.accent = "#e0a458"

require("sidebar") -- loads ~/.config/orpheus/sidebar.lua
require("search")  -- loads ~/.config/orpheus/search.lua
```

Everything orpheus exposes lives on the global `orpheus` table, so most config
files start by aliasing the pieces they use (`local O = orpheus`, `local ui = O.ui`,
and so on).

## Startup order (and why it matters)

Understanding when `init.lua` runs makes it much easier to know what is already
available at the top level of your config:

1. Runtime & playlists load: `orpheus.ui`, `orpheus.playlist`, `orpheus.library`,
   and `orpheus.player` are initialized, and your saved `.m3u` playlists are read.
2. Default GUI builds: all default widgets (`now_playing`, `tracklist`,
   `controls`, etc.) and default keybindings are registered.
3. Your `init.lua` runs: you can restyle, move, hide, or remove default
   widgets, change `orpheus.config` / `orpheus.theme`, and inspect saved playlists.
4. Session & library kick off:
    - If you passed files or folders on the command line (`#orpheus.args > 0`),
      orpheus scans and plays them.
    - Otherwise, it restores your previous session (if `restore_session` is
      `true`) and starts scanning `orpheus.config.music_dirs` (if `autoscan` is
      `true`).
5. `ready` fires: startup is complete.

> Good to know: Because library scanning happens _after_ step 3,
> `orpheus.library.tracks` is still empty at the top level of `init.lua`. If you
> want to do something once your tracks are loaded, listen for the
> `library_scanned` event:
>
> ```lua
> orpheus.on("library_scanned", function(count)
> 	orpheus.log("Loaded", count, "tracks")
> end)
> ```

## Errors won't lock you out

`init.lua` runs inside a protected call (`xpcall`). If you make a typo or throw
an error in your config, orpheus won't crash on startup: it prints the full
Lua traceback to `stderr`, shows a red notification toast in the window, and
keeps running with the default GUI.

## Try the bundled examples

If you want to see a full multi-file setup right away, `examples/` includes a
playlist sidebar, sort and add to playlist buttons, live search, album cover art,
and a clock:

- **Linux:**
    ```sh
    mkdir -p ~/.config/orpheus && cp examples/*.lua ~/.config/orpheus/
    ```
- **Windows:**
  Copy the files in `%LOCALAPPDATA%\Programs\orpheus\examples\` and paste them in
  `%LOCALAPPDATA%\orpheus`.
