# Spawning Processes, Files & Utilities

Use `O.spawn` to run programs asynchronously. The UI never blocks, and the
callback receives stdout, stderr and the exit status. Combined with curl,
this covers HTTP. `O.checksum` provides the md5 that the last.fm API
signatures need.

```lua
O.spawn({ "curl", "-s", "https://example.org" }, function(out, err, status) ... end)
O.spawn({ "sh", "-c", "cat > /tmp/x" }, { stdin = "data", cwd = "/tmp" }, cb)
O.shell("notify-send 'orpheus' 'hello'")
O.checksum(str[, "md5"|"sha1"|"sha256"|"sha512"])
```

Other helpers:

- `O.fs.scan(dir, exts)`, `O.fs.list(dir)`, `O.fs.stat(path)` (returns
  `{size, mtime, dir}`) and `O.fs.mkdir(path)`.
- `O.util` provides `format_time`, `split`, `trim`, `basename`, `dirname`,
  `extension`, `exists`, `read_file`, `write_file`, `url_encode` and
  `shell_quote`.
- `O.util.save(path, table)` and `O.util.load(path)` persist plain Lua data.
