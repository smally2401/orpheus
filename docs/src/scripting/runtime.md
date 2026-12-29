# Replacing the Runtime

The runtime modules (`orpheus.core`, `orpheus.ui`, `orpheus.library`,
`orpheus.playlist`, `orpheus.player`, `orpheus.default`) are compiled into
the binary. A file at `~/.config/orpheus/orpheus/<name>.lua` takes
precedence over the built-in module, so you can drop in a completely
different default GUI as `orpheus/default.lua`. When hacking on the
runtime, `--runtime runtime/` loads it from the source tree without
rebuilding.
