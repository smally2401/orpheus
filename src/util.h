/// @file
/// @brief Logging, fatal error reporting, and abort on OOM allocation helpers.

#ifndef ORPHEUS_UTIL_H
#define ORPHEUS_UTIL_H

#include <stddef.h>

/// @brief Print a formatted falat error to stderr and exit with status 1.
///
/// Prefixes the message with "orpheus: fatal: " and appends a newline. Does not
/// return.
///
/// @param fmt printf-style format string.
/// @param ... Format arguments.
void die(const char* fmt, ...);

/// @brief Print a formatted diagnostic message to stderr.
///
/// Prefixes the message with "orpheus: " and appends a newline.
///
/// @param fmt printf-style format string.
/// @param ... Format arguments.
void log_msg(const char* fmt, ...);

/// @brief Allocate @p n bytes, exiting via die() on out-of-memory.
///
/// Zero byte requests allocate 1 byte so the returned pointer is always
/// non-NULL and safe to pass to free().
///
/// @param n Number of bytes to allocate.
/// @return Non-NULL pointer to allocated memory (caller owns).
void* xmalloc(size_t n);

/// @brief Allocate zero-initialized memory for an array, exiting on OOM.
///
/// Zero counts or element sizes are treated as 1 so the returned pointer is
/// always non-NULL and safe to pass to free().
///
/// @param n Number of elements.
/// @param size Size of each element in bytes.
/// @return Non-NULL pointer to allocated memory (caller owns).
void* xcalloc(size_t n, size_t size);

/// @brief Resize a heap allocation, exiting on OOM.
///
/// Passing @p n == 0 resizes to 1 byte rather than freeing, so the returned
/// pointer is always non-NULL.
///
/// @param p Existing allocation (or NULL to allocate fresh memory).
/// @param n New size in bytes.
/// @return Non-NULL pointer to resized memory (caller owns).
void* xrealloc(void* p, size_t n);

/// @brief Duplicate @p n bytes from @p s as a NUL-terminated string, exiting on
/// OOM.
/// @param s Source buffer (at least @p n bytes).
/// @param n Number of bytes to copy before appending '\\0'.
/// @return Newly allocated NUL-terminated string (caller must free()).
char* xstrndup(const char* s, size_t n);

/// @brief Duplicate a NUL-terminated string, exiting via die() on OOM.
/// @param s Source NUL-terminated string.
/// @return Newly allocated copy of @p s (caller must free()).
char* xstrdup(const char* s);

#endif
