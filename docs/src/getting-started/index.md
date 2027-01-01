# Getting Started

This section walks you from installing orpheus to customizing it with your first
`init.lua`.

You don't actually need a config file to use orpheus: on first launch it
automatically scans your music folder (`~/Music` or your system's XDG Music
directory), caches tags for fast restarts, and remembers your volume, playback
modes and last track when you close it. Whenever you're ready to tweak how it
behaves or looks, everything lives in plain Lua.

## In this section

- **[Installation](installation.md)** - requirements and installing with `install.py`.
- **[The Config File & Startup Order](config.md)** - where `init.lua` lives, how `require` works and what loads in what order.
- **[Settings & Paths](settings.md)** - changing `music_dirs`, supported extensions, startup scan behavior, and XDG directories.
- **[Colors & Theme](theme.md)** - customizing colors, fonts, padding and per-widget styles.
- **[Keybindings](keybindings.md)** - default shortcuts and how to bind or unbind your own keys.
