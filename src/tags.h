/// @file
/// @brief Audio metadata and embedded cover art reader.

#ifndef ORPHEUS_TAGS_H
#define ORPHEUS_TAGS_H

#include <stdbool.h>
#include <stddef.h>

/// @brief Callback invoked for each metadata tag read from a file.
///
/// Keys are lowecase Vorbis comment style names (e.g. "title", "artist",
/// "album", "albumartist", "tracknumber", "date", "genre"), plus a synthetic
/// "duration" key in seconds ("%.3f") when known.
///
/// @param key   Null-terminated UTF-8 tag name (valid only during the call).
/// @param value Null-terminated UTF-8 tag value (valid only during the call).
/// @param ud    User-data pointer passed throught from tags_read().
typedef void (*TagFn)(const char* key, const char* value, void* ud);

/// @brief Read metadata tags and duration from an audio file.
///
/// Supports MP3 (ID3v1 and ID3v2.2-2.4), FLAC, Ogg Vorbis/Opus and WAV (RIFF
/// LIST INFO and id3 chunks).
///
/// @param path Path to the audio file (UTF-8).
/// @param fn   Callback invoked for each tag (may be NULL).
/// @param ud   User data pointer forwarded to @p fn.
/// @return true if the file was opened and parsed, false if it could not be
/// read.
bool tags_read(const char* path, TagFn fn, void* ud);

/// @brief Extract embedded cover art from an audio file.
///
/// Reads ID3v2 APIC/PIC frames, FLAC PICTURE blocks, or Vorbis/Opus
/// METADATA_BLOCK_PICTURE comments, preferring front cover art (type 3).
///
/// @param path Path to the audio file (UTF-8).
/// @param data Out-parameter receiving a heap-allocated image buffer on
/// success, or NULL on failure. Caller must free(*data).
/// @param len  Out-parameter receiving the image byte length, or 0 on failure.
/// @return true if an embedded image was found, false otherwise.
bool tags_read_picture(const char* path, unsigned char** data, size_t* len);

#endif
