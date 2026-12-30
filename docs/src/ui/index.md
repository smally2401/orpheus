# User Interface

Everything you see in orpheus is a **widget tree** managed by `orpheus.ui`
and rooted at `orpheus.ui.root`.

Every visible frame, orpheus walks that tree from `ui.root` down through its
children, computes each widget's position and size from its parent, clips
drawing to its bounds and draws it. Mouse and keyboard events flow back
through the same tree, hitting the top-most widget under the cursor (or the
focused widget for keys) and bubbling up to parents if unhandled.

Because the tree is plain Lua tables, you don't need to rebuild anything from
scratch to customize it: you can tweak fields on existing widgets, remove ones
you don't want, attach your own widgets anywhere, or define brand new widget
classes.

## In this section

- **[Default Widgets](default-widgets.md)** - the built-in layour, widget IDs.
  and how to move, hide, or remove them.
- **[Geometry & Layout](geometry.md)** - how `x`, `y`, `w`, and `h` work
  (pixels, negative anchors, stretching, percentages, and functions).
- **[Built-in Widgets](widgets.md)** - `Widget`, `Box`, `Label`, `Button`,
  `Slider`, `TextInput`, `List`, and `Image`, plus their fields and methods.
- **[Overlays (Popups, Prompts & Toasts)](overlays.md)** - context menus,
  text prompts, notifications, and custom overlays.
- **[Custom Widgets & Callbacks](custom-widgets.md)** - extending widgets with
  `:extend`, drawing in `render`, and handling mouse/key events.
