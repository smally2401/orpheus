/// @file
/// @brief Lua C API module registration and graphics/color helpers.

#ifndef ORPHEUS_API_H
#define ORPHEUS_API_H

#include <SDL3/SDL.h>
#include <lauxlib.h>
#include <lua.h>

/// @brief Register `orpheus.gfx` and the `orpheus.Font` / `orpheus.Image`
/// types.
///
/// Expects the `orpheus` table at the top of @p L's stack (left on top). Also
/// loads the default 14 px `"sans-serif"` font if fontconfig resolves one.
///
/// @param L Lua state with the `orpheus` table on top of the stack
void api_gfx_open(lua_State* L);

/// @brief Register `orpheus.window` (size, title, FPS, input, clipboard,
/// cursor).
///
/// Expects the `orpheus` table at the top of @p L's stack (left on top).
///
/// @param L Lua state with the `orpheus` table on top of the stack.
void api_window_open(lua_State* L);

/// @brief Register `orpheus.audio` and `orpheus.tags`.
///
/// Expects the `orpheus` table at the top of @p L's stack (left on top).
///
/// @param L Lua state with the `orpheus` table on top of the stack.
void api_audio_open(lua_State* L);

/// @brief Register `orpheus.fs` and top-level system helpers (`spawn`,
/// `checksum`, `time`, `unix_time`, `quit`).
///
/// Expects the `orpheus` table at the top of @p L's stack (left on top).
///
/// @param L Lua state with the `orpheus` table on top of the stack.
void api_sys_open(lua_State* L);

/// @brief Release graphics registry references before closing @p L.
/// @param L Lua state being shut down.
void api_gfx_shutdown(lua_State* L);

/// @brief Reset the graphics clip stack and clear the renderer clip rectangle.
///
/// Call once per visible frame before dispatching `"frame"` to Lua.
void api_gfx_begin_frame(void);

/// @brief Parse a Lua color argument at @p idx into a normalized SDL_FColor.
///
/// Accepts `nil`/none (opaque white), a hex string (`#rgb`, `#rgba`, `#rrggbb`,
/// `#rrggbbaa`, with or without `#`), or an array table `{r, g, b[, a]}` with
/// 0–255 channel values. Raises a Lua error on invalid format or type.
///
/// @param L Lua state.
/// @param idx Stack index of the color argument.
/// @return Normalized RGBA color with channels in [0.0, 1.0].
SDL_FColor api_check_color(lua_State* L, int idx);

#endif
