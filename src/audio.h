/// @file
/// @brief Audio playback engine and stream control (miniaudio wrapper).

#ifndef ORPHEUS_AUDIO_H
#define ORPHEUS_AUDIO_H

#include <stdbool.h>

/// @brief Playback state of the current audio stream.
typedef enum
{
    AUDIO_STOPPED, ///< No track loaded, or stopped.
    AUDIO_PLAYING, ///< Currently playing.
    AUDIO_PAUSED,  ///< Loaded and paused at the current position.
} AudioState;

/// @brief Initialize the audio playback engine.
/// @return true on success, false if no playback device could be opened.
bool audio_init(void);

/// @brief Unload any active track and shut down the audio engine.
void audio_shutdown(void);

/// @brief Unload the current track (if any) and open @p path for streaming
/// @param path Path to the audio file (UTF-8).
/// @param err  Optional out-parameter set to a static error description on
/// failure.
/// @return true on success, false on failure.
bool audio_load(const char* path, const char** err);

/// @brief Unload the current track and reset state to AUDIO_STOPPED.
void audio_unload(void);

/// @brief Start or resume playback.
void audio_play(void);

/// @brief Pause playback if currently playing.
void audio_pause(void);

/// @brief Stop playback and rewind to the beginning
void audio_stop(void);

/// @brief Seek to a position in the current track.
/// @param seconds Target position in seconds (clamped to [0, duration]).
/// @return true on success, false if no track is loaded or seeking fails.
bool audio_seek(double seconds);

/// @brief Get the current playback cursor position.
/// @return Position in seconds, or 0 if no track is loaded.
double audio_position(void);

/// @brief Get the loaded stream's duration
/// @return Duration in seconds, or 0 if unloaded or unknown.
double audio_duration(void);

/// @brief Set the master output volume.
/// @param v Linear volume, clampled to [0.0, 1.0].
void audio_set_volume(float v);

/// @brief Get the current master output volume in [0.0, 1.0].
/// @return Current linear volume.
float audio_volume(void);

/// @brief Get the current playback state.
/// @return Current AudioState.
AudioState audio_state(void);

/// @brief Get the path of the currently loaded track.
/// @return Loaded file path, or NULL if nothing is loaded (valid until
/// unload/load).
const char* audio_path(void);

/// @brief Poll whether the playing track has reached the end.
///
/// Resets the state to AUDIO_STOPPED when true. Intended to be called from the
/// main loop instead of reacting on miniaudio's audio thread.
///
/// @return true once when playback finishes, false otherwise.
bool audio_poll_finished(void);

#endif
