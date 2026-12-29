/// @brief Global application state and version macro.

#ifndef ORPHEUS_APP_H
#define ORPHEUS_APP_H

#include <stdbool.h>

#include <SDL3/SDL.h>
#include <lua.h>

/// @brief Semantic verison string exposed as `orpheus.version` and `--version`.
#define ORPHEUS_VERSION "0.2.0"

/// @brief Global application state shared across C subsystems.
typedef struct
{
    SDL_Window* window;     ///< Main SDL window.
    SDL_Renderer* renderer; ///< 2D renderer attacked to @ref window.
    lua_State* L;  ///< Active Lua state, or NULL outside script lifetime.
    bool running;  ///< Main loop flag (set true before script_init()).
    int exit_code; ///< Process exit status set by `orpheus.quit()`.
    int fps;       ///< Active frame rate limit (default 60, range 1-240).
    int idle_fps;  ///< Idle frame rate limit (default 60, range 1-240).
    const char* config_file; ///< `--config` path overriding default init.lua.
    const char*
        runtime_dir; ///< `--runtime` directory checked before embedded files.
} App;

/// @brief Singleton application state defined in main.c.
extern App app;

#endif
