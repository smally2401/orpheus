# Scripting & Integration

Beyond tweaking widgets and playlists, orpheus gives you direct access to its
event bus, timers, 2D drawing primitives, window controls, filesystem helpers,
and asynchronous process spawning.

This is where you go when you want to wire orpheus into the rest of your
desktop: scrobbling plays with `curl`, firing desktop notifications, drawing
custom visualizers, adding global window controls, or even replacing parts of
the built-in Lua runtime itself.

## In this section

- **[Events & Timers](events-timers.md)** - listening for playback, library, and input events,
  emitting your own, and scheduling `O.after` / `O.every` timers.
- **[Drawing & Window API](gfx-window.md)** - `orpheus.gfx` primitives, fonts, images, cover art,
  clipping, and `orpheus.window` controls.
- **[Spawning Processes, Files & Utilities](external.md)** - async subprocesses (`O.spawn` /
  `O.shell`), checksums, `orpheus.fs`, and `orpheus.util` helpers.
- **[Replacing the Runtime](runtime.md)** - overriding compiled-in Lua modules from your config
  directory or hacking on them with `--runtime`.
