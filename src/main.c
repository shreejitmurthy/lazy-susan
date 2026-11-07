#include <stdio.h>
#include <stdint.h>

#include "sokol/sokol_gfx.h"
#include "sokol/sokol_app.h"
#include "sokol/sokol_log.h"
#include "sokol/sokol_glue.h"

#include "sokol/util/sokol_gl.h"
#include "fontstash/src/fontstash.h"
#include "sokol/util/sokol_fontstash.h"

#include "cglm/cglm.h"

#define FONT_PATH "res/fonts/Silver.ttf"

static sg_pass_action pass_action;

static struct {
    FONScontext* fons;
    int font;
    float dpi_scale;
} text_renderer = { .font = FONS_INVALID };

static void text_begin(void) {
    text_renderer.dpi_scale = sapp_dpi_scale();

    sgl_defaults();
    sgl_matrix_mode_projection();
    sgl_ortho(0.0f, sapp_widthf(), sapp_heightf(), 0.0f, -1.0f, 1.0f);
    sgl_matrix_mode_modelview();

    fonsClearState(text_renderer.fons);
}

typedef struct text_draw_desc_t {
    vec2 pos;
    float size;
    uint32_t color;
    const char* text;
} text_draw_desc_t;

static void text_draw(text_draw_desc_t desc) {
    float x = desc.pos[0];
    float y = desc.pos[1];
    float size = desc.size;
    uint32_t color = desc.color;
    const char* text = desc.text;
    
    if (!text || size <= 0.0f) {
        return;
    }

    const float dpi = text_renderer.dpi_scale;
    FONScontext* fons = text_renderer.fons;
    fonsSetFont(fons, text_renderer.font);
    fonsSetSize(fons, size * dpi);
    fonsSetAlign(fons, FONS_ALIGN_LEFT | FONS_ALIGN_TOP);
    fonsSetColor(fons, color);
    fonsDrawText(fons, x * dpi, y * dpi, text, NULL);
}

static void init(void) {
    sg_setup(&(sg_desc){
        .environment = sglue_environment(),
        .logger.func = slog_func,
    });

    sgl_setup(&(sgl_desc_t){
        .depth_format = SG_PIXELFORMAT_NONE,
        .logger.func  = slog_func,
    });

    text_renderer.fons = sfons_create(&(sfons_desc_t){
        .width  = 1024,
        .height = 1024
    });

    if (!text_renderer.fons) {
        fprintf(stderr, "Failed to create Fontstash context.\n");
        sapp_request_quit();
        return;
    }
    
    // Synchronous loading. Fontstash owns the file data and frees it on destroy.
    text_renderer.font = fonsAddFont(text_renderer.fons, "default", FONT_PATH);
    if (text_renderer.font == FONS_INVALID) {
        fprintf(stderr, "Failed to load font: %s\n", FONT_PATH);
        sapp_request_quit();
        return;
    }
    
    pass_action = (sg_pass_action) {
        .colors[0] = {
            .load_action = SG_LOADACTION_CLEAR,
            .clear_value = { 0.2f, 0.3f, 0.3f, 1.0f }
        }
    };
}

static void frame(void) {
    if (!text_renderer.fons || text_renderer.font == FONS_INVALID) {
        return;
    }

    text_begin();

    text_draw((text_draw_desc_t){
        {10, 10}, 
        32.0f, 
        sfons_rgba(255, 255, 255, 255), 
        "Hello, World!"
    });

    sfons_flush(text_renderer.fons);

    sg_begin_pass(&(sg_pass){ .action = pass_action, .swapchain = sglue_swapchain() });
    sgl_draw();
    sg_end_pass();
    sg_commit();
}

static void cleanup(void) {
    if (text_renderer.fons) {
        sfons_destroy(text_renderer.fons);
        text_renderer.fons = NULL;
    }
    sgl_shutdown();
    sg_shutdown();
}

static void event(const sapp_event* e) {
    if (e->type == SAPP_EVENTTYPE_KEY_DOWN) {
        if (e->key_code == SAPP_KEYCODE_ESCAPE) {
            sapp_request_quit();
        }
    }
}

sapp_desc sokol_main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    return (sapp_desc) {
        .init_cb            = init,
        .frame_cb           = frame,
        .cleanup_cb         = cleanup,
        .event_cb           = event,
        .width              = 800,
        .height             = 600,
        .high_dpi           = true,
        .window_title       = "lazy-susan",
        .depth_format       = SAPP_PIXELFORMAT_NONE,
        .icon.sokol_default = true,
        .logger.func        = slog_func,
    };
}
