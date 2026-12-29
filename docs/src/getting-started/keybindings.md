# Keybindings

Key names are SDL's, lowercased(`space`, `return`, `left`, `f11`, `a`,
`=`). Modifiers are always written in the order `ctrl+alt+shift+super`.

```lua
ui.bind("ctrl+f", function()
	ui.set_focus(ui.get("search"))
end)
ui.bind("n", function()
	player.next()
end)
ui.unbind("space")
```

The defaults are: `space` play/pause, `left`/`right` seek +/-5 s,
`ctrl+left`/`ctrl+right` previous/next, `-`/`=` volume, `ctrl+q` quit.
The focused widget sees keys first. While a text input has focus, plain
keys are typed instead of triggering bindings. Ctrl and alt combos still
reach your bindings
