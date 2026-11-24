//
// Created by Shreejit Murthy on 24/11/2026
//

#pragma once

#include "sokol/sokol_gfx.h"

#include "glm/glm.hpp"

#include "sokol/util/sokol_gl.h"
#include "fontstash/src/fontstash.h"
#include "sokol/util/sokol_fontstash.h"

#define TC1(r, g, b, a) sfons_rgba(r, g, b, a)
#define TC2(r, g, b)    sfons_rgba(r, g, b, 255)

#define GET_MACRO(_1, _2, _3, _4, NAME, ...) NAME
#define tcol(...) GET_MACRO(__VA_ARGS__, TC1, TC2)(__VA_ARGS__)

static struct {
    FONScontext* fons;
    int font;
    float dpi_scale;
} TextRenderer = { .font = FONS_INVALID };

typedef struct TextDraw {
    glm::vec2 pos;
    float size;
    uint32_t color;
    const char* text;
} TextDraw;

void init_text();
bool precheck_text();
void begin_text();
void draw_text(TextDraw desc);
void flush_text();
void cleanup_text();
