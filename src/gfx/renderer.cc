//
// Created by Sherejit Murthy on 28/11/2026
// 

#include "gfx/renderer.hh"

Renderer renderer{};

void init_renderer(sg_pass_action pa) {
    sg_desc desc{};
    desc.environment = sglue_environment();
    desc.logger.func = slog_func;
    sg_setup(desc);

    sgl_desc_t sgl_desc{};
    sgl_desc.depth_format = SG_PIXELFORMAT_DEPTH;
    sgl_desc.logger.func  = slog_func;
    sgl_setup(sgl_desc);

    renderer.pass_action = pa;
}

void cleanup_renderer() {
    sgl_shutdown();
    sg_shutdown();
}
