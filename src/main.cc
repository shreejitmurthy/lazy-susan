#include "renderer/renderer.hh"
#include "renderer/text.hh"

#include "shaders/triangle.glsl.h"

static sg_pipeline pip;
static sg_bindings bind;

static void init(void) {
    init_renderer((sg_pass_action){
        .colors[0].load_action = SG_LOADACTION_CLEAR,
        .colors[0].clear_value = { 0.2f, 0.3f, 0.3f, 1.0f }
    });

    float vertices[] = {
        // positions          // colors
        0.0f,  0.5f, 0.5f,    1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f,    0.0f, 1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f,   0.0f, 0.0f, 1.0f, 1.0f
    };

    sg_buffer_desc buf_desc{};
    buf_desc.data = SG_RANGE(vertices);
    buf_desc.label = "vertex-buffer";
    bind.vertex_buffers[0] = sg_make_buffer(&buf_desc);

    sg_shader shd = sg_make_shader(triangle_shader_desc(sg_query_backend()));

    sg_pipeline_desc pip_desc{};
    pip_desc.shader = shd,
    pip_desc.layout.attrs[ATTR_triangle_position].format = SG_VERTEXFORMAT_FLOAT3;
    pip_desc.layout.attrs[ATTR_triangle_color0].format = SG_VERTEXFORMAT_FLOAT4;
    pip_desc.label = "triangle-pipeline";

    pip = sg_make_pipeline(&pip_desc);

    init_text();
}

static void frame(void) {
    if (!precheck_text()) {
        return;
    }

    begin_text();

    draw_text((TextDraw){
        {450, 80}, 
        32.0f,
        tcol(255, 255, 255),
        "this si epic cod",
        FONT_BOLDPIXELS
    });

    flush_text();

    sg_begin_pass((sg_pass){ .action = renderer.pass_action, .swapchain = sglue_swapchain() });

    sg_apply_pipeline(pip);
    sg_apply_bindings(&bind);
    sg_draw(0, 3, 1);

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
