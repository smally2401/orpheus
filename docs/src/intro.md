# Introduction

orpheus is a small, scriptable music player written in C with SDL3, miniaudio
and Lua.

The C core plays audio, reads tags and draws basic shapes. Everything you
see (the layout, widgets, playlists, keybindings) is written in Lua, so it
can be changed from a config file.

Supported formats: **MP3, FLAC, Ogg Vorbis, Wav**
