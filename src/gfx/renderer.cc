//
// Created by Sherejit Murthy on 28/11/2026
// 

#include "gfx/renderer.hh"

#include "app/log.hh"

Renderer renderer{};

void init_renderer(sg_pass_action pa) {
    new_logger("gfx", LOGTYPE_ERROR);
    fetch_logger("gfx")->set_pattern("[%n] [%^%l%$] %v");
    
    sg_desc desc{};
    desc.environment = sglue_environment();
    desc.logger.func = lazy_logger;
    desc.logger.user_data = fetch_logger("gfx").get();
    sg_setup(desc);

    sgl_desc_t sgl_desc{};
    sgl_desc.depth_format = SG_PIXELFORMAT_DEPTH;
    sgl_desc.logger.func  = lazy_logger;
    sgl_desc.logger.user_data = fetch_logger("gfx").get();
    sgl_setup(sgl_desc);

    renderer.pass_action = pa;
}

void cleanup_renderer() {
    sgl_shutdown();
    sg_shutdown();
}
