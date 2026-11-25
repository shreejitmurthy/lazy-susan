#include "renderer/renderer.hh"
#include "renderer/text.hh"

static void init(void) {
    init_renderer((sg_pass_action){
        .colors[0].load_action = SG_LOADACTION_CLEAR,
        .colors[0].clear_value = { 0.2f, 0.3f, 0.3f, 1.0f }
    });

    init_text();
}

static void frame(void) {
    if (!precheck_text()) {
        return;
    }

    begin_text();

    draw_text((TextDraw){
        {10, 10}, 
        32.0f,
        tcol(255, 255, 255),
        "Hello, World!",
        FONT_SILVER
    });

    draw_text((TextDraw){
        {450, 80}, 
        32.0f,
        tcol(255, 255, 255),
        "this si epic cod",
        FONT_BOLDPIXELS
    });

    flush_text();

    sg_begin_pass((sg_pass){ .action = renderer.pass_action, .swapchain = sglue_swapchain() });
    sgl_draw();
    sg_end_pass();
    sg_commit();
}

static void cleanup(void) {
    cleanup_text();
    cleanup_renderer();
}

static void event(const sapp_event* e) {
    if (e->type == SAPP_EVENTTYPE_KEY_DOWN) {
        if (e->key_code == SAPP_KEYCODE_ESCAPE) {
            sapp_request_quit();
        }
    }
}

sapp_desc sokol_main(int argc, char** argv) {
    // Suppress clang warning
    (void)argc;
    (void)argv;
    
    sapp_desc desc{};
    desc.init_cb            = init;
    desc.frame_cb           = frame;
    desc.cleanup_cb         = cleanup;
    desc.event_cb           = event;
    desc.width              = 800;
    desc.height             = 600;
    desc.high_dpi           = true;
    desc.window_title       = "LAZY SUSAN";
    desc.depth_format       = SAPP_PIXELFORMAT_NONE;
    desc.icon.sokol_default = true;
    desc.logger.func        = slog_func;

    return desc;
}
