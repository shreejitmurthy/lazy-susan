#include "app/log.hh"
#include "game/game.hh"

sapp_desc sokol_main(int argc, char** argv) {
    // Suppress clang warning
    (void)argc;
    (void)argv;

    logger_new("app", LOGTYPE_ERROR);
    
    sapp_desc desc{};
    desc.init_cb            = game_init;
    desc.frame_cb           = game_frame;
    desc.cleanup_cb         = game_cleanup;
    desc.event_cb           = game_event;
    desc.width              = 1280;
    desc.height             = 720;
    desc.high_dpi           = true;
    desc.window_title       = "LAZY SUSAN";
    desc.depth_format       = SAPP_PIXELFORMAT_DEPTH;
    desc.icon.sokol_default = true;
    desc.logger.func        = lazy_logger;
    desc.logger.user_data   = fetch_logger("app").get();

    return desc;
}
