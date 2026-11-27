//
// Created by Shreejit Murthy on 24/11/2026
//

#pragma once

#include "text.hh"

#include "sokol/sokol_app.h"
#include "sokol/sokol_log.h"
#include "sokol/sokol_glue.h"

typedef struct Renderer {
    sg_pass_action pass_action;
} Renderer;

static Renderer renderer;

void init_renderer(sg_pass_action pa) {
    sg_desc desc{};
    desc.environment = sglue_environment();
    desc.logger.func = slog_func;
    sg_setup(desc);

    sgl_desc_t sgl_desc{};
    sgl_desc.depth_format = SG_PIXELFORMAT_NONE;
    sgl_desc.logger.func  = slog_func;
    sgl_setup(sgl_desc);

    renderer.pass_action = pa;
}

void cleanup_renderer() {
    sgl_shutdown();
    sg_shutdown();
}
