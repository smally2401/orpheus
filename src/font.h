#ifndef ORPHEUS_FONT_H
#define ORPHEUS_FONT_H

#include <stddef.h>

#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>

typedef struct Font Font;

Font* font_load(SDL_Renderer* r, const char* spec, float px, const char** err);
void font_free(Font* f);
void font_shutdown(void);

float font_line_height(const Font* f);
float font_size(const Font* f);
float font_draw(Font* f, const char* s, float x, float y, SDL_FColor color);
float font_measure(Font* f, const char* s, size_t len, float* height);
size_t font_fit(Font* f, const char* s, float max_w);

#endif
