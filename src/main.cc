#include "game/game.hh"

void keys(int k) {
    switch (k) {
        case SAPP_KEYCODE_ESCAPE:
            sapp_request_quit();
        // default:
            // TODO
            // push_key_to_buffer(k);
    }
}

static void event(const sapp_event* e) {
    poll_keyboard(e, &keys);
}

sapp_desc sokol_main(int argc, char** argv) {
    // Suppress clang warning
    (void)argc;
    (void)argv;
    
    sapp_desc desc{};
    desc.init_cb            = game_init;
    desc.frame_cb           = game_frame;
    desc.cleanup_cb         = game_cleanup;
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
