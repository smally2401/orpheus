# Keybindings

orpheus lets you bind any key or modifier combo to a Lua function with
`orpheus.ui.bind`. Because `init.lua` runs after the default bindings are set,
you can add new shortcuts, override existing ones, or remove defaults you don't
want.

## Quick example

```lua
local ui = orpheus.ui
local player = orpheus.player

ui.bind("n", function()
	player.next()
end)

ui.bind("ctrl+shift+s", function()
	player.set_shuffle(not player.shuffle)
end)

ui.unbind("space") -- remove a default binding
```

## Key & modifier format

Key names are SDL's key names, lowecased (for example `"space"`, `"return"`,
`"escape"`, `"left"`, `"right"`, `"f11"`, `"a"`, `"="`, `"-"`).

When modifiers are held, they are always joined with `+` in this fixed order:

```text
ctrl+alt+shift+super+<key>
```

For example: `"ctrl+q"`, `"ctrl+alt+r"`, `"shift+up"`

## Default shortcuts

| key                        | action                        |
| -------------------------- | ----------------------------- |
| `space`                    | Play / pause                  |
| `left` / `right`           | Seek 5 seconds back / forward |
| `ctrl+left` / `ctrl+right` | Previous / next track         |
| `-` / `=`                  | Volume down / up by 5%        |
| `ctrl+q`                   | Quit orpheus                  |

When the tracklist (`ui.List`) has focus, it also handles `up`, `down`,
`pageup`, `pagedown`, `home`, `end` (with `shift` to extend selection),
`ctrl+a` to select all, and `return` / `keypad enter` to play.

## How keys are routed

Understanding the order keys are checked explains why typing in a search box
doesn't pause your music:

1. Focused widget first: the currently focused widget gets `on_key` first
   (and can let it bubble up to parent widgets).
    - While a `TextInput` is focused, plain keys (like `space` or `a`) are
      swallowed so you can type normally.
    - `ctrl+...` and `alt+...` combos pass through, so global shortcuts like
      `ctrl+f` or `ctrl+q` still work while typing.
2. Top overlay: if an overlay is open, `escape` closes it (unless
   `dismissable = false`), and modal overlays block global bindings until closed.
3. Global bindings: if nothing above handled the key, `ui.bindings[combo]`
   is called.

## Reference

`ui.bind(combo, fn)`

Register or replace a global keybinding.

- `combo` (`string`): key or modifier combo (e.g. `"ctrl+f"`).
- `fn` (`function(key, mods, repeat)`): handler called on `key_down`.
    - `key` (`string`): lowercased key name.
    - `mods` (`string`): active modifiers (or `""` if none).
    - `repeat` (`boolean`): `true` if this is a key-repeat event.

`ui.unbind(combo)`

Remove a global keybinding.

- `combo` (`string`): key or modifier combo to remove.
