/// @file
/// @brief Lua runtime host, event dispatch, and protected call helper.

#ifndef ORPHEUS_SCRIPT_H
#define ORPHEUS_SCRIPT_H

#include <stdbool.h>

#include <lua.h>

/// @brief Initialize the Lua state, register bindings and boot the runtime.
///
/// Sets up `package.path` (user config dir) and the `orpheus.*` searcher
/// (`--runtime` directory falling back to embedded files), populates the global
/// `orpheus` table and runs `require("orpheus.boot")`. Exits via die() on
/// allocation or boot failure.
///
/// @param nfiles Number of CLI file/directory arguments in @p files.
/// @param files Array of CLI path arguments (canonicalized into
/// `orpheus.args`).
void script_init(int nfiles, char** files);

/// @brief Emit the `"quit"` event and tear down the Lua state.
///
/// Safe to call if not initialized. Must run before SDL_DestroyRenderer() so
/// Lua `__gc` finalizers can destroy font and image textures cleanly.
void script_shutdown(void);

/// @brief Invoke `orpheus._event(name, ...)` in Lua.
///
/// No-op if the Lua state is closed or `orpheus._event` is not a function.
/// Errors are caught and logged by script_pcall().
///
/// @param name Event name (e.g. `"frame"`, `"key_down"`, `"track_end"`).
/// @param fmt Format string (NULL or `""`for no arguments), each character
/// reads one variadic argument:
/// - `'i'`: `int` (Lua integer)
/// - `'n'`: `double` (Lua number)
/// - `'s'`: `const char*` (Lua string)
/// - `'b'`: `int` (Lua boolean)
/// @param ... Arguments matching @p fmt.
void script_event(const char* name, const char* fmt, ...);

/// @brief Call a Lua function with a traceback error handler.
///
/// Expects the callable at `top - nargs` and @p nargs arguments above it on the
/// stack. On success, pops the callable and arguments, leaves @p nres results,
/// and returns true. On failure, logs the traceback via log_msg(), pops the
/// error message adn returns false.
///
/// @param L Lua state.
/// @param nargs Number of arguments pushed above the callable.
/// @param nres Number of expected return values (or `LUA_MULTRET`)-
/// @return true on success, false if a Lua error occurred.
bool script_pcall(lua_State* L, int nargs, int nres);

#endif
