#include "font.h"

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL_blendmode.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <fontconfig/fontconfig.h>
#include <glib.h>
#include <glib/gtypes.h>

#include "stb_truetype.h"

#include "util.h"

#define PAGE_SIZE 1024
#define MAX_FACES 16
#define KERN_CACHE 4096

typedef struct
{
    char* path;
    int index;
    unsigned char* data;
    stbtt_fontinfo info;
} Face;

typedef struct
{
    short face;
    short page;
    int gi;
    SDL_FRect src;
    float xoff;
    float yoff;
    float adv;
} Glyph;

struct Font
{
    SDL_Renderer* r;
    float px;
    Face* faces[MAX_FACES];
    float scale[MAX_FACES];
    int nfaces;
    float baseline;
    float line_h;
    GHashTable* glyphs;
    SDL_Texture** pages;
    int npages;
    int sx;
    int sy;
    int sh;
    struct
    {
        uint64_t key;
        float val;
    } kern[KERN_CACHE];
};

static GPtrArray* faces;
static bool fc_ready;

static void fc_init(void)
{
    if (!fc_ready)
    {
        fc_ready = FcInit();
    }
}

static Face* face_get(const char* path, int index)
{
    if (!faces)
    {
        faces = g_ptr_array_new();
    }

    for (guint i = 0; i < faces->len; i++)
    {
        Face* f = faces->pdata[i];
        if (f->index == index && !strcmp(f->path, path))
        {
            return f->data ? f : NULL;
        }
    }

    Face* f = xcalloc(1, sizeof *f);
    f->path = xstrdup(path);
    f->index = index;
    g_ptr_array_add(faces, f);
    gsize len;
    gchar* data;
    if (!g_file_get_contents(path, &data, &len, NULL))
    {
        return NULL;
    }

    int off = stbtt_GetFontOffsetForIndex((unsigned char*)data, index);
    if (off < 0 || !stbtt_InitFont(&f->info, (unsigned char*)data, off))
    {
        g_free(data);
        return NULL;
    }

    f->data = (unsigned char*)data;
    return f;
}

static Face* fc_resolve(const char* spec, int codepoint)
{
    fc_init();
    if (!fc_ready)
    {
        return NULL;
    }

    FcPattern* pat =
        spec ? FcNameParse((const FcChar8*)spec) : FcPatternCreate();
    if (!pat)
    {
        return NULL;
    }

    FcCharSet* cs = NULL;
    if (codepoint >= 0)
    {
        cs = FcCharSetCreate();
        FcCharSetAddChar(cs, (FcChar32)codepoint);
        FcPatternAddCharSet(pat, FC_CHARSET, cs);
    }

    FcPatternAddBool(pat, FC_SCALABLE, FcTrue);
    FcConfigSubstitute(NULL, pat, FcMatchPattern);
    FcDefaultSubstitute(pat);
    FcResult res;
    FcPattern* m = FcFontMatch(NULL, pat, &res);
    Face* face = NULL;
    if (m)
    {
        FcChar8* file = NULL;
        int idx = 0;
        FcCharSet* mcs = NULL;
        bool ok = FcPatternGetString(m, FC_FILE, 0, &file) == FcResultMatch;
        FcPatternGetInteger(m, FC_INDEX, 0, &idx);
        if (ok && codepoint >= 0)
        {
            ok = FcPatternGetCharSet(m, FC_CHARSET, 0, &mcs) == FcResultMatch &&
                 FcCharSetHasChar(mcs, (FcChar32)codepoint);
        }

        if (ok)
        {
            face = face_get((const char*)file, idx);
        }

        FcPatternDestroy(m);
    }

    if (cs)
    {
        FcCharSetDestroy(cs);
    }

    FcPatternDestroy(pat);
    return face;
}

static int font_add_face(Font* f, Face* face)
{
    for (int i = 0; i < f->nfaces; i++)
    {
        if (f->faces[i] == face)
        {
            return i;
        }
    }

    if (f->nfaces == MAX_FACES)
    {
        return -1;
    }

    f->faces[f->nfaces] = face;
    f->scale[f->nfaces] = stbtt_ScaleForPixelHeight(&face->info, f->px);
    return f->nfaces++;
}

Font* font_load(SDL_Renderer* r, const char* spec, float px, const char** err)
{
    Face* face;
    if (strchr(spec, '/'))
    {
        face = g_file_test(spec, G_FILE_TEST_IS_REGULAR) ? face_get(spec, 0)
                                                         : NULL;
    }
    else
    {
        face = fc_resolve(spec, -1);
    }
    if (!face)
    {
        if (err)
        {
            *err = "font not found or unsupported";
        }
        return NULL;
    }

    Font* f = xcalloc(1, sizeof *f);
    f->r = r;
    f->px = px < 1 ? 1 : px;
    font_add_face(f, face);

    int asc;
    int desc;
    int gap;
    stbtt_GetFontVMetrics(&face->info, &asc, &desc, &gap);

    f->baseline = roundf((float)asc * f->scale[0]);
    f->line_h = ceilf((float)(asc - desc + gap) * f->scale[0]);
    f->glyphs =
        g_hash_table_new_full(g_direct_hash, g_direct_equal, NULL, free);

    return f;
}

void font_free(Font* f)
{
    if (!f)
    {
        return;
    }

    for (int i = 0; i < f->npages; i++)
    {
        SDL_DestroyTexture(f->pages[i]);
    }

    free((void*)f->pages);
    g_hash_table_destroy(f->glyphs);
    free(f);
}

void font_shutdown(void)
{
    if (faces)
    {
        for (guint i = 0; i < faces->len; i++)
        {
            Face* fc = faces->pdata[i];
            g_free(fc->data);
            free(fc->path);
            free(fc);
        }

        g_ptr_array_free(faces, TRUE);
        faces = NULL;
    }

    if (fc_ready)
    {
        FcFini();
    }

    fc_ready = false;
}

float font_line_height(const Font* f)
{
    return f->line_h;
}

float font_size(const Font* f)
{
    return f->px;
}

static SDL_Texture* new_page(Font* f)
{
    SDL_Texture* t =
        SDL_CreateTexture(f->r, SDL_PIXELFORMAT_RGBA32,
                          SDL_TEXTUREACCESS_STATIC, PAGE_SIZE, PAGE_SIZE);
    if (!t)
    {
        return NULL;
    }

    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(t, SDL_SCALEMODE_NEAREST);
    void* zero = xcalloc((size_t)PAGE_SIZE * PAGE_SIZE, 4);
    SDL_UpdateTexture(t, NULL, zero, PAGE_SIZE * 4);
    free(zero);

    f->pages = (SDL_Texture**)xrealloc(
        (void*)f->pages, sizeof *f->pages * (size_t)(f->npages + 1));
    f->pages[f->npages] = t;
    f->npages++;

    f->sx = 0;
    f->sy = 0;
    f->sh = 0;
    return t;
}

static bool pack(Font* f, int w, int h, int* px, int* py)
{
    if (w + 2 > PAGE_SIZE || h + 2 > PAGE_SIZE)
    {
        return false;
    }

    if (f->npages == 0 && !new_page(f))
    {
        return false;
    }

    if (f->sx + w + 1 > PAGE_SIZE)
    {
        f->sx = 0;
        f->sy += f->sh + 1;
        f->sh = 0;
    }

    if (f->sy + h + 1 > PAGE_SIZE && !new_page(f))
    {
        return false;
    }

    *px = f->sx;
    *py = f->sy;
    f->sx += w + 1;
    if (h > f->sh)
    {
        f->sh = h;
    }

    return true;
}

static int find_face(Font* f, int cp, int* gi)
{
    for (int i = 0; i < f->nfaces; i++)
    {
        *gi = stbtt_FindGlyphIndex(&f->faces[i]->info, cp);
        if (*gi)
        {
            return i;
        }
    }

    Face* fb = cp > 32 ? fc_resolve(NULL, cp) : NULL;
    if (fb)
    {
        int i = font_add_face(f, fb);
        if (i >= 0 && (*gi = stbtt_FindGlyphIndex(&fb->info, cp)))
        {
            return i;
        }
    }

    *gi = 0;
    return 0;
}

static const Glyph* glyph(Font* f, int cp)
{
    // NOLINTNEXTLINE(performance-no-int-to-ptr)
    Glyph* g = g_hash_table_lookup(f->glyphs, GINT_TO_POINTER(cp));
    if (g)
    {
        return g;
    }

    g = xcalloc(1, sizeof *g);
    g->page = -1;
    // NOLINTNEXTLINE(performance-no-int-to-ptr)
    g_hash_table_insert(f->glyphs, GINT_TO_POINTER(cp), g);

    int gi;
    int fi = find_face(f, cp, &gi);
    g->face = (short)fi;
    g->gi = gi;
    const stbtt_fontinfo* info = &f->faces[fi]->info;
    float sc = f->scale[fi];
    int adv;
    int lsb;
    stbtt_GetGlyphHMetrics(info, gi, &adv, &lsb);
    g->adv = (float)adv * sc;

    int x0;
    int y0;
    int x1;
    int y1;
    stbtt_GetGlyphBitmapBox(info, gi, sc, sc, &x0, &y0, &x1, &y1);
    int w = x1 - x0;
    int h = y1 - y0;
    int px;
    int py;
    if (w <= 0 || h <= 0 || !pack(f, w, h, &px, &py))
    {
        return g;
    }

    unsigned char* mono = xmalloc((size_t)w * (size_t)h);
    stbtt_MakeGlyphBitmap(info, mono, w, h, w, sc, sc, gi);
    unsigned char* rgba = xmalloc((size_t)w * (size_t)h * 4);
    for (int i = 0; i < w * h; i++)
    {
        rgba[(i * 4) + 0] = 255;
        rgba[(i * 4) + 1] = 255;
        rgba[(i * 4) + 2] = 255;
        rgba[(i * 4) + 3] = mono[i];
    }

    SDL_Rect dst = { px, py, w, h };
    SDL_UpdateTexture(f->pages[f->npages - 1], &dst, rgba, w * 4);
    free(mono);
    free(rgba);

    g->page = (short)(f->npages - 1);
    g->src = (SDL_FRect){ (float)px, (float)py, (float)w, (float)h };
    g->xoff = (float)x0;
    g->yoff = (float)y0 + f->baseline;

    return g;
}

static float kern(Font* f, const Glyph* a, const Glyph* b)
{
    if (!a || a->face != b->face)
    {
        return 0;
    }

    uint64_t key = (((uint64_t)(uint32_t)a->gi << 32 | (uint32_t)b->gi) * 16) +
                   (uint64_t)b->face + 1;
    size_t slot =
        (size_t)((key * 0x9E3779B97F4A7C15ull) >> 52) & (KERN_CACHE - 1);

    if (f->kern[slot].key != key)
    {
        f->kern[slot].key = key;
        f->kern[slot].val = (float)stbtt_GetGlyphKernAdvance(
                                &f->faces[b->face]->info, a->gi, b->gi) *
                            f->scale[b->face];
    }

    return f->kern[slot].val;
}

static int next_cp(const char** s, const char* end)
{
    const char* p = *s;
    gunichar c = g_utf8_get_char_validated(p, end - p);
    if (c == (gunichar)-1 || c == (gunichar)-2)
    {
        *s = p + 1;
        return 0xFFFD;
    }

    *s = g_utf8_next_char(p);
    return (int)c;
}

static float layout(Font* f, const char* s, size_t len, float x, float y,
                    const SDL_FColor* color, float* height)
{
    const char* end = s + len;
    float pen = 0;
    float maxw = 0;
    float lines = 1;
    const Glyph* prev = NULL;

    while (s < end && *s)
    {
        int cp = next_cp(&s, end);
        if (cp == '\n')
        {
            if (pen > maxw)
            {
                maxw = pen;
            }

            pen = 0;
            lines++;
            prev = NULL;
            continue;
        }

        if (cp == '\t')
        {
            pen += glyph(f, ' ')->adv * 4;
            prev = NULL;
            continue;
        }

        const Glyph* g = glyph(f, cp);
        pen += kern(f, prev, g);
        if (color && g->page >= 0)
        {
            SDL_Texture* t = f->pages[g->page];
            SDL_FRect dst = {
                roundf(x + pen + g->xoff),
                roundf(y + ((lines - 1) * f->line_h) + g->yoff),
                g->src.w,
                g->src.h,
            };

            SDL_SetTextureColorModFloat(t, color->r, color->g, color->b);
            SDL_SetTextureAlphaModFloat(t, color->a);
            SDL_RenderTexture(f->r, t, &g->src, &dst);
        }

        pen += g->adv;
        prev = g;
    }

    if (pen > maxw)
    {
        maxw = pen;
    }

    if (height)
    {
        *height = lines * f->line_h;
    }

    return ceilf(maxw);
}

float font_draw(Font* f, const char* s, float x, float y, SDL_FColor color)
{
    return layout(f, s, strlen(s), x, y, &color, NULL);
}

float font_measure(Font* f, const char* s, size_t len, float* height)
{
    return layout(f, s, len, 0, 0, NULL, height);
}

size_t font_fit(Font* f, const char* s, float max_w)
{
    const char* start = s;
    const char* end = s + strlen(s);
    float pen = 0;
    const Glyph* prev = NULL;

    while (s < end)
    {
        const char* at = s;
        int cp = next_cp(&s, end);
        const Glyph* g = glyph(f, cp == '\t' || cp == '\n' ? ' ' : cp);
        float k = kern(f, prev, g);
        if (pen + k + g->adv > max_w)
        {
            return (size_t)(at - start);
        }

        pen += k + g->adv;
        prev = g;
    }

    return (size_t)(end - start);
}
