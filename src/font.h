/// @file
/// @brief TrueType font loading, glyph atlas, fallback resolution and text
/// layout.

#ifndef ORPHEUS_FONT_H
#define ORPHEUS_FONT_H

#include <stddef.h>

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>

/// @brief Opaque font instance (scaled metrics, atlas textures, fallback faces,
/// kerning cache).
typedef struct Font Font;

/// @brief Load a font at a given pixel size.
///
/// If @p spec contains '/', it is trated as a font file path, otherwise it is
/// resolved via fontconfig (e.g. "sans-serif", "monospace:bold"). Missing
/// glyphs are resolved later via fontconfig fallback faces.
///
/// @param r SDL renderer used to create glyph atlas textures.
/// @param spec Font file path or fonconfig pattern.
/// @param px Target pixel height (clamped to at least 1).
/// @param err Optional out-parameter set to a static error description on
/// failure.
/// @return Newly allocated Font on successs (free with font_free()) or NULL on
/// failure.
Font* font_load(SDL_Renderer* r, const char* spec, float px, const char** err);

/// @brief Destroy a font's atlas textures and free the Font instance.
///
/// Safe to call with NULL. Must be called before destroying the SDL_Renderer
/// passed to font_load().
///
/// @param f Font to free (may be NULL).
void font_free(Font* f);

/// @brief Free all cached font face buffers and shut down fontconfig.
///
/// Call at program exit after all Font instances have been freed.
void font_shutdown(void);

/// @brief Get the font's vertical line advance in pixels.
/// @param f Font instance.
/// @return Line height in pixels (rounded up from primary face metrics).
float font_line_height(const Font* f);

/// @brief Get the font's configured pixel size.
/// @param f Font instance.
/// @return Pixel height (>= 1).
float font_size(const Font* f);

/// @brief Draw a null-terminated UTF-8 string using @p f.
///
/// Supports '\\n' line breaks and '\\t' (4 spaces), invalid UTF-8 bytes are
/// replaced with U+FFFD. Note: may mutate @p f by caching new glyphs/faces.
///
/// @param f Font instance.
/// @param s Null-terminated UTF-8 string.
/// @param x Left X coordinate in pixels.
/// @param y Top Y coordinate in pixels.
/// @param color Text tint and alpha.
/// @return Width of the widest line in pixels (rounded up).
float font_draw(Font* f, const char* s, float x, float y, SDL_FColor color);

/// @brief Measure up to @p len bytes of a UTF-8 string without drawing.
///
/// Stops at @p len bytes or the first NUL byte.
///
/// @param f Font instance.
/// @param s UTF-8 string.
/// @param len Maximum number of bytes to measure.
/// @param height Optional out-parameter set to total height (lines *
/// line_height).
/// @return Width of the widest line in pixels (rounded up).
float font_measure(Font* f, const char* s, size_t len, float* height);

/// @brief Find how many leading bytes of @p s fir within @p max_w pixels on one
/// line.
///
/// Treats '\\t' and '\\n' as a single space. Always stops on a valid UTF-8
/// codepoint boundary.
///
/// @param f Font instance.
/// @param s Null-terminated UTF-8 string.
/// @param max_w Maximum allowed width in pixels.
/// @return Byte length of the fitting prefix (0..strlen(s)).
size_t font_fit(Font* f, const char* s, float max_w);

#endif
