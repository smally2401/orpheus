#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_image/SDL_image.h>
#include <glib.h>
#include <glib/gtypes.h>
#include <lauxlib.h>
#include <lua.h>

#include "api.h"
#include "app.h"
#include "font.h"
#include "tags.h"

#define FONT_MT "orpheus.Font"
#define IMAGE_MT "orpheus.Image"
#define CLIP_DEPTH 64

typedef struct
{
    Font* f;
} LFont;

typedef struct
{
    SDL_Texture* t;
    int w;
    int h;
} LImage;

static int default_font_ref = LUA_NOREF;
static SDL_Rect clips[CLIP_DEPTH];
static int nclips;

static int hexval(char c)
{
    if (c >= '0' && c <= '9')
    {
        return c - '0';
    }

    if (c >= 'a' && c <= 'f')
    {
        return c - 'a' + 10;
    }

    if (c >= 'A' && c <= 'F')
    {
        return c - 'A' + 10;
    }

    return -1;
}

SDL_FColor api_check_color(lua_State* L, int idx)
{
    SDL_FColor c = { 1, 1, 1, 1 };
    if (lua_type(L, idx) == LUA_TSTRING)
    {
        size_t n;
        const char* s = lua_tolstring(L, idx, &n);
        if (n && *s == '#')
        {
            s++;
            n--;
        }

        int v[8];
        for (size_t i = 0; i < n && i < 8; i++)
        {
            if ((v[i] = hexval(s[i])) < 0)
            {
                luaL_error(L, "invalid color '%s'", lua_tostring(L, idx));
            }
        }

        if (n == 3 || n == 4)
        {
            c.r = (float)v[0] / 15.0f;
            c.g = (float)v[1] / 15.0f;
            c.b = (float)v[2] / 15.0f;
            c.a = n == 4 ? (float)v[3] / 15.0f : 1;
        }
        else if (n == 6 || n == 8)
        {
            c.r = (float)((v[0] * 16) + v[1]) / 255.0f;
            c.g = (float)((v[2] * 16) + v[3]) / 255.0f;
            c.b = (float)((v[4] * 16) + v[5]) / 255.0f;
            c.a = n == 8 ? (float)((v[6] * 16) + v[7]) / 255.0f : 1;
        }
        else
        {
            luaL_error(L, "invalid color '%s'", lua_tostring(L, idx));
        }
    }
    else if (lua_istable(L, idx))
    {
        float* ch[4] = { &c.r, &c.g, &c.b, &c.a };
        for (int i = 0; i < 4; i++)
        {
            lua_rawgeti(L, idx, i + 1);
            if (lua_isnumber(L, -1))
            {
                *ch[i] = (float)lua_tonumber(L, -1) / 255.0f;
            }

            lua_pop(L, 1);
        }
    }
    else if (!lua_isnoneornil(L, idx))
    {
        luaL_typeerror(L, idx, "color");
    }

    return c;
}

static void set_color(SDL_FColor c)
{
    SDL_SetRenderDrawColorFloat(app.renderer, c.r, c.g, c.b, c.a);
}

static Font* opt_font(lua_State* L, int idx)
{
    if (!lua_isnoneornil(L, idx))
    {
        return ((LFont*)luaL_checkudata(L, idx, FONT_MT))->f;
    }

    if (default_font_ref == LUA_NOREF)
    {
        return NULL;
    }

    lua_rawgeti(L, LUA_REGISTRYINDEX, default_font_ref);
    LFont* lf = lua_touserdata(L, -1);
    lua_pop(L, 1);
    return lf ? lf->f : NULL;
}

static int l_font(lua_State* L)
{
    const char* spec = luaL_checkstring(L, 1);
    float px = (float)luaL_optnumber(L, 2, 14);
    const char* err = NULL;
    Font* f = font_load(app.renderer, spec, px, &err);
    if (!f)
    {
        lua_pushnil(L);
        lua_pushfstring(L, "%s: %s", spec, err);
        return 2;
    }

    LFont* lf = lua_newuserdatauv(L, sizeof *lf, 0);
    lf->f = f;
    luaL_setmetatable(L, FONT_MT);
    return 1;
}

static int l_font_gc(lua_State* L)
{
    LFont* lf = luaL_checkudata(L, 1, FONT_MT);
    font_free(lf->f);
    lf->f = NULL;
    return 0;
}

static int l_default_font(lua_State* L)
{
    if (!lua_isnoneornil(L, 1))
    {
        luaL_checkudata(L, 1, FONT_MT);
        lua_pushvalue(L, 1);
        if (default_font_ref != LUA_NOREF)
        {
            luaL_unref(L, LUA_REGISTRYINDEX, default_font_ref);
        }

        default_font_ref = luaL_ref(L, LUA_REGISTRYINDEX);
    }

    if (default_font_ref == LUA_NOREF)
    {
        lua_pushnil(L);
    }
    else
    {
        lua_rawgeti(L, LUA_REGISTRYINDEX, default_font_ref);
    }

    return 1;
}

static float line_height(Font* f)
{
    return f ? font_line_height(f) : SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
}

static int l_line_height(lua_State* L)
{
    lua_pushnumber(L, (double)line_height(opt_font(L, 1)));
    return 1;
}

static int l_measure(lua_State* L)
{
    size_t n;
    const char* s = luaL_checklstring(L, 1, &n);
    Font* f = opt_font(L, 2);
    float h;
    float w;

    if (f)
    {
        w = font_measure(f, s, n, &h);
    }
    else
    {
        w = (float)(g_utf8_strlen(s, (gssize)n) *
                    SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE);
        h = SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
    }

    lua_pushnumber(L, (double)w);
    lua_pushnumber(L, (double)h);
    return 2;
}

static int l_fit(lua_State* L)
{
    const char* s = luaL_checkstring(L, 1);
    float maxw = (float)luaL_checknumber(L, 2);
    Font* f = opt_font(L, 3);
    if (!f)
    {
        lua_settop(L, 1);
        return 1;
    }

    size_t all = strlen(s);
    if (font_fit(f, s, maxw) == all)
    {
        lua_settop(L, 1);
        return 1;
    }

    static const char ell[] = "\xE2\x80\xA6";
    float ew = font_measure(f, ell, 3, NULL);
    size_t n = maxw > ew ? font_fit(f, s, maxw - ew) : 0;
    while (n > 0 && s[n - 1] == ' ')
    {
        n--;
    }

    luaL_Buffer b;
    luaL_buffinit(L, &b);
    luaL_addlstring(&b, s, n);
    if (maxw >= ew)
    {
        luaL_addlstring(&b, ell, 3);
    }

    luaL_pushresult(&b);
    return 1;
}

static int l_text(lua_State* L)
{
    const char* s = luaL_checkstring(L, 1);
    float x = (float)luaL_checknumber(L, 2);
    float y = (float)luaL_checknumber(L, 3);
    SDL_FColor c = api_check_color(L, 4);
    Font* f = opt_font(L, 5);
    float w;

    if (f)
    {
        w = font_draw(f, s, x, y, c);
    }
    else
    {
        set_color(c);
        SDL_RenderDebugText(app.renderer, x, y, s);
        w = (float)(strlen(s) * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE);
    }

    lua_pushnumber(L, (double)w);
    return 1;
}

static int l_font_index_height(lua_State* L)
{
    LFont* lf = luaL_checkudata(L, 1, FONT_MT);
    lua_pushnumber(L, (double)font_line_height(lf->f));
    return 1;
}

static int l_font_index_size(lua_State* L)
{
    LFont* lf = luaL_checkudata(L, 1, FONT_MT);
    lua_pushnumber(L, (double)font_size(lf->f));
    return 1;
}

static int l_font_measure(lua_State* L)
{
    luaL_checkudata(L, 1, FONT_MT);
    lua_settop(L, 2);
    lua_insert(L, 1);
    return l_measure(L);
}

static int l_font_fit(lua_State* L)
{
    luaL_checkudata(L, 1, FONT_MT);
    lua_settop(L, 3);
    lua_rotate(L, 1, -1);
    return l_fit(L);
}

static int l_rect(lua_State* L)
{
    SDL_FRect r = {
        (float)luaL_checknumber(L, 1),
        (float)luaL_checknumber(L, 2),
        (float)luaL_checknumber(L, 3),
        (float)luaL_checknumber(L, 4),
    };

    set_color(api_check_color(L, 5));
    SDL_RenderFillRect(app.renderer, &r);
    return 0;
}

static int l_outline(lua_State* L)
{
    float x = (float)luaL_checknumber(L, 1);
    float y = (float)luaL_checknumber(L, 2);
    float w = (float)luaL_checknumber(L, 3);
    float h = (float)luaL_checknumber(L, 4);
    set_color(api_check_color(L, 5));
    float t = (float)luaL_optnumber(L, 6, 1);
    if (t <= 0)
    {
        return 0;
    }

    if (t * 2 >= w || t * 2 >= h)
    {
        SDL_FRect r = { x, y, w, h };
        SDL_RenderFillRect(app.renderer, &r);
        return 0;
    }

    SDL_FRect r[4] = {
        { x,         y,         w, t           },
        { x,         y + h - t, w, t           },
        { x,         y + t,     t, h - (2 * t) },
        { x + w - t, y + t,     t, h - (2 * t) },
    };

    SDL_RenderFillRects(app.renderer, r, 4);
    return 0;
}

static int l_line(lua_State* L)
{
    set_color(api_check_color(L, 5));
    SDL_RenderLine(app.renderer, (float)luaL_checknumber(L, 1),
                   (float)luaL_checknumber(L, 2), (float)luaL_checknumber(L, 3),
                   (float)luaL_checknumber(L, 4));

    return 0;
}

static int l_poly(lua_State* L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    SDL_FColor c = api_check_color(L, 2);
    int n = (int)lua_rawlen(L, 1) / 2;
    if (n < 3)
    {
        return 0;
    }

    SDL_Vertex* v = lua_newuserdatauv(L, sizeof *v * (size_t)n, 0);
    for (int i = 0; i < n; i++)
    {
        lua_rawgeti(L, 1, (i * 2) + 1);
        lua_rawgeti(L, 1, (i * 2) + 2);
        v[i].position.x = (float)lua_tonumber(L, -2);
        v[i].position.y = (float)lua_tonumber(L, -1);
        v[i].color = c;
        v[i].tex_coord.x = 0;
        v[i].tex_coord.y = 0;
        lua_pop(L, 2);
    }

    int ni = (n - 2) * 3;
    int* idx = lua_newuserdatauv(L, sizeof *idx * (size_t)ni, 0);
    for (int i = 0; i < n - 2; i++)
    {
        ptrdiff_t offset = (ptrdiff_t)i * 3;
        idx[offset] = 0;
        idx[offset + 1] = i + 1;
        idx[offset + 2] = i + 2;
    }

    SDL_RenderGeometry(app.renderer, NULL, v, n, idx, ni);
    return 0;
}

static int l_clip(lua_State* L)
{
    SDL_Rect r = {
        (int)luaL_checknumber(L, 1),
        (int)luaL_checknumber(L, 2),
        (int)luaL_checknumber(L, 3),
        (int)luaL_checknumber(L, 4),
    };

    if (r.w < 0)
    {
        r.w = 0;
    }

    if (r.h < 0)
    {
        r.h = 0;
    }

    if (nclips == CLIP_DEPTH)
    {
        return luaL_error(L, "clip stack overflow");
    }

    if (nclips > 0)
    {
        SDL_Rect out;
        if (!SDL_GetRectIntersection(&clips[nclips - 1], &r, &out))
        {
            out = (SDL_Rect){ r.x, r.y, 0, 0 };
        }

        r = out;
    }

    clips[nclips] = r;
    nclips++;
    SDL_SetRenderClipRect(app.renderer, &r);
    return 0;
}

static int l_unclip(lua_State* L)
{
    (void)L;
    if (nclips > 0)
    {
        nclips--;
    }

    SDL_SetRenderClipRect(app.renderer, nclips ? &clips[nclips - 1] : NULL);
    return 0;
}

static int push_image(lua_State* L, SDL_Texture* t)
{
    if (!t)
    {
        lua_pushnil(L);
        lua_pushstring(L, SDL_GetError());
        return 2;
    }

    LImage* im = lua_newuserdatauv(L, sizeof *im, 0);
    im->t = t;
    float w;
    float h;
    SDL_GetTextureSize(t, &w, &h);
    im->w = (int)w;
    im->h = (int)h;
    SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    luaL_setmetatable(L, IMAGE_MT);
    return 1;
}

static int l_image(lua_State* L)
{
    return push_image(L, IMG_LoadTexture(app.renderer, luaL_checkstring(L, 1)));
}

static int l_cover(lua_State* L)
{
    unsigned char* data;
    size_t len;
    if (!tags_read_picture(luaL_checkstring(L, 1), &data, &len))
    {
        lua_pushnil(L);
        return 1;
    }

    SDL_IOStream* io = SDL_IOFromConstMem(data, len);
    SDL_Texture* t = io ? IMG_LoadTexture_IO(app.renderer, io, true) : NULL;
    free(data);
    return push_image(L, t);
}

static int l_image_gc(lua_State* L)
{
    LImage* im = luaL_checkudata(L, 1, IMAGE_MT);
    if (im->t)
    {
        SDL_DestroyTexture(im->t);
    }

    im->t = NULL;
    return 0;
}

static int l_image_size(lua_State* L)
{
    LImage* im = luaL_checkudata(L, 1, IMAGE_MT);
    lua_pushinteger(L, im->w);
    lua_pushinteger(L, im->h);
    return 2;
}

static int l_draw(lua_State* L)
{
    LImage* im = luaL_checkudata(L, 1, IMAGE_MT);
    if (!im->t)
    {
        return 0;
    }

    SDL_FRect d = { (float)luaL_checknumber(L, 2),
                    (float)luaL_checknumber(L, 3),
                    (float)luaL_optnumber(L, 4, im->w),
                    (float)luaL_optnumber(L, 5, im->h) };

    SDL_SetTextureAlphaModFloat(im->t, (float)luaL_optnumber(L, 6, 1));
    SDL_RenderTexture(app.renderer, im->t, NULL, &d);
    return 0;
}

void api_gfx_open(lua_State* L)
{
    static const luaL_Reg font_m[] = {
        { "height",  l_font_index_height },
        { "size",    l_font_index_size   },
        { "measure", l_font_measure      },
        { "fit",     l_font_fit          },
        { NULL,      NULL                },
    };

    static const luaL_Reg image_m[] = {
        { "size", l_image_size },
        { NULL,   NULL         },
    };

    static const luaL_Reg fns[] = {
        { "rect",         l_rect         },
        { "outline",      l_outline      },
        { "line",         l_line         },
        { "poly",         l_poly         },
        { "text",         l_text         },
        { "measure",      l_measure      },
        { "fit",          l_fit          },
        { "line_height",  l_line_height  },
        { "font",         l_font         },
        { "default_font", l_default_font },
        { "image",        l_image        },
        { "cover",        l_cover        },
        { "draw",         l_draw         },
        { "clip",         l_clip         },
        { "unclip",       l_unclip       },
        { NULL,           NULL           },
    };

    luaL_newmetatable(L, FONT_MT);
    lua_pushcfunction(L, l_font_gc);
    lua_setfield(L, -2, "__gc");
    luaL_newlib(L, font_m); // NOLINT(readability-math-missing-parentheses)
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);

    luaL_newmetatable(L, IMAGE_MT);
    lua_pushcfunction(L, l_image_gc);
    lua_setfield(L, -2, "__gc");
    luaL_newlib(L, image_m); // NOLINT(readability-math-missing-parentheses)
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);

    luaL_newlib(L, fns); // NOLINT(readability-math-missing-parentheses)
    lua_pushcfunction(L, l_font);
    lua_pushstring(L, "sans-serif");
    lua_pushnumber(L, 14);
    lua_call(L, 2, 1);

    if (!lua_isnil(L, -1))
    {
        default_font_ref = luaL_ref(L, LUA_REGISTRYINDEX);
    }
    else
    {
        lua_pop(L, 1);
    }

    lua_setfield(L, -2, "gfx");
}

void api_gfx_shutdown(lua_State* L)
{
    if (default_font_ref != LUA_NOREF)
    {
        luaL_unref(L, LUA_REGISTRYINDEX, default_font_ref);
    }

    default_font_ref = LUA_NOREF;
}

void api_gfx_begin_frame(void)
{
    nclips = 0;
    SDL_SetRenderClipRect(app.renderer, NULL);
}
