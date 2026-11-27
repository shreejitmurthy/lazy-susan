//
// Created by Shreejit Murthy on 24/11/2026
//

#include "gfx/text.hh"

#include "sokol/sokol_app.h"

static int load_and_check_font(const char* name, const char* path) {
    int font = fonsAddFont(TextRenderer.fons, name, path);

    if (font == FONS_INVALID) {
        fprintf(stderr, "Failed to load font: %s (%s)\n", name, path);
    }

    return font;
}

void init_text() {
    sfons_desc_t fons_desc{};
    fons_desc.width  = 1024;
    fons_desc.height = 1024;

    TextRenderer.fons = sfons_create(&fons_desc);

    if (!TextRenderer.fons) {
        fprintf(stderr, "Failed to create Fontstash context.\n");
        sapp_request_quit();
        return;
    }

    // I hate this but it's annoyingly useful.
    const struct {
        int id;
        const char* name;
        const char* path;
    } fonts[] = {
        { FONT_SILVER,     "silver",     "res/fonts/Silver.ttf"     },
        { FONT_BOLDPIXELS, "boldpixels", "res/fonts/BoldPixels.ttf" }
    };

    for (const auto& font : fonts) {
        int handle = load_and_check_font(font.name, font.path);

        if (handle == FONS_INVALID) {
            sapp_request_quit();
            return;
        }

        TextRenderer.fonts[font.id] = handle;
    }
}

bool precheck_text() {
    return TextRenderer.fons || TextRenderer.font == FONS_INVALID;
}

void begin_text() {
    TextRenderer.dpi_scale = sapp_dpi_scale();

    sgl_defaults();
    sgl_matrix_mode_projection();
    sgl_ortho(0.0f, sapp_widthf(), sapp_heightf(), 0.0f, -1.0f, 1.0f);
    sgl_matrix_mode_modelview();

    fonsClearState(TextRenderer.fons);
}

void draw_text(TextDraw desc) {
    float x = desc.pos.x;
    float y = desc.pos.y;
    float size = desc.size;
    uint32_t color = desc.color;
    const char* text = desc.text;
    
    if (!text || size <= 0.0f) {
        return;
    }

    const float dpi   = TextRenderer.dpi_scale;
    FONScontext* fons = TextRenderer.fons;
    fonsSetFont(fons, TextRenderer.fonts[desc.font]);
    fonsSetSize(fons, size * dpi);
    fonsSetAlign(fons, FONS_ALIGN_LEFT | FONS_ALIGN_TOP);
    fonsSetColor(fons, color);
    fonsDrawText(fons, x * dpi, y * dpi, text, NULL);
}

void flush_text() {
    sfons_flush(TextRenderer.fons);
}

void cleanup_text() {
    if (TextRenderer.fons) {
        sfons_destroy(TextRenderer.fons);
        TextRenderer.fons = NULL;
    }
}
