//
// Created by Shreejit Murthy on 28/11/2026
//

#include "game/game.hh"

#include <cmath>
#include <cstdio>
#include <chrono>
#include <ctime>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "shaders/cube.glsl.h"

#include "gfx/gui.hh"
#include "sokol/util/sokol_imgui.h"

#include "app/util.hh"

constexpr float vertices[] = {
    -1.0, -1.0, -1.0,   1.0, 0.0, 0.0, 1.0,
     1.0, -1.0, -1.0,   1.0, 0.0, 0.0, 1.0,
     1.0,  1.0, -1.0,   1.0, 0.0, 0.0, 1.0,
    -1.0,  1.0, -1.0,   1.0, 0.0, 0.0, 1.0,

    -1.0, -1.0,  1.0,   0.0, 1.0, 0.0, 1.0,
     1.0, -1.0,  1.0,   0.0, 1.0, 0.0, 1.0,
     1.0,  1.0,  1.0,   0.0, 1.0, 0.0, 1.0,
    -1.0,  1.0,  1.0,   0.0, 1.0, 0.0, 1.0,

    -1.0, -1.0, -1.0,   0.0, 0.0, 1.0, 1.0,
    -1.0,  1.0, -1.0,   0.0, 0.0, 1.0, 1.0,
    -1.0,  1.0,  1.0,   0.0, 0.0, 1.0, 1.0,
    -1.0, -1.0,  1.0,   0.0, 0.0, 1.0, 1.0,

     1.0, -1.0, -1.0,   1.0, 0.5, 0.0, 1.0,
     1.0,  1.0, -1.0,   1.0, 0.5, 0.0, 1.0,
     1.0,  1.0,  1.0,   1.0, 0.5, 0.0, 1.0,
     1.0, -1.0,  1.0,   1.0, 0.5, 0.0, 1.0,

    -1.0, -1.0, -1.0,   0.0, 0.5, 1.0, 1.0,
    -1.0, -1.0,  1.0,   0.0, 0.5, 1.0, 1.0,
     1.0, -1.0,  1.0,   0.0, 0.5, 1.0, 1.0,
     1.0, -1.0, -1.0,   0.0, 0.5, 1.0, 1.0,

    -1.0,  1.0, -1.0,   1.0, 0.0, 0.5, 1.0,
    -1.0,  1.0,  1.0,   1.0, 0.0, 0.5, 1.0,
     1.0,  1.0,  1.0,   1.0, 0.0, 0.5, 1.0,
     1.0,  1.0, -1.0,   1.0, 0.0, 0.5, 1.0
};

constexpr uint16_t indices[] = {
     0,  1,  2,    0,  2,  3,
     6,  5,  4,    7,  6,  4,
     8,  9, 10,    8, 10, 11,
    14, 13, 12,   15, 14, 12,
    16, 17, 18,   16, 18, 19,
    22, 21, 20,   23, 22, 20
};

constexpr int index_count = static_cast<int>(sizeof(indices) / sizeof(indices[0]));

struct Cube {
    sg_buffer buffer{};
    sg_shader shader{};
    sg_pipeline pip{};
    sg_bindings bind{};
    cube_vs_params_t params{};
    float rotation_x = 0.0f;
    float rotation_y = 0.0f;
};

Cube cube{};

void init_cube() {
    sg_buffer_desc desc{};
    desc.size = sizeof(vertices) + sizeof(indices);
    desc.usage.vertex_buffer = true;
    desc.usage.index_buffer = true;
    desc.usage.write_unsealed = true;
    desc.label = "cube-vertices-and-indices";
    cube.buffer = sg_make_buffer(&desc);

    sg_write_buffer_desc write{};
    write.dst.buffer = cube.buffer;
    write.src.data = SG_RANGE(vertices);
    sg_write_buffer_unsealed(&write);

    write.dst.offset = sizeof(vertices);
    write.src.data = SG_RANGE(indices);
    sg_write_buffer_unsealed(&write);
    sg_seal_buffer(cube.buffer);

    cube.bind.vertex_buffers[0] = cube.buffer;
    cube.bind.index_buffer = cube.buffer;
    cube.bind.index_buffer_offset = static_cast<int>(sizeof(vertices));

    cube.shader = sg_make_shader(cube_main_shader_desc(sg_query_backend()));

    sg_pipeline_desc pip{};
    pip.shader = cube.shader;
    pip.layout.attrs[ATTR_cube_main_position].format = SG_VERTEXFORMAT_FLOAT3;
    pip.layout.attrs[ATTR_cube_main_color0].format = SG_VERTEXFORMAT_FLOAT4;
    pip.index_type = SG_INDEXTYPE_UINT16;
    pip.cull_mode = SG_CULLMODE_BACK;
    pip.depth.write_enabled = true;
    pip.depth.compare = SG_COMPAREFUNC_LESS_EQUAL;
    pip.label = "cube-pipeline";
    cube.pip = sg_make_pipeline(&pip);
}

cube_vs_params_t compute_vsparams(float aspect) {
    const glm::mat4 rotate_x = glm::rotate(
        glm::mat4(1.0f),
        glm::radians(cube.rotation_x),
        glm::vec3(1.0f, 0.0f, 0.0f)
    );
    const glm::mat4 rotate_y = glm::rotate(
        glm::mat4(1.0f),
        glm::radians(cube.rotation_y),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    const glm::mat4 model = rotate_x * rotate_y;

    const glm::mat4 view = glm::lookAtRH(
        glm::vec3(0.0f, 1.5f, 4.0f),
        glm::vec3(0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    const glm::mat4 projection = glm::perspectiveRH_ZO(
        glm::radians(60.0f), aspect, 0.1f, 100.0f
    );

    cube_vs_params_t params{};
    params.mvp = projection * view * model;
    return params;
}

static const char* fetch_time() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);

    // Use Windows `localtime_s` or Unix `localtime_r` in multithreaded
    std::tm* local_tm = std::localtime(&now_c);

    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%d-%m-%Y_%H:%M:%S", local_tm);
    return buffer;
}

static bool show_debug = false;

void on_key(int k) {
    switch (k) {
        case SAPP_KEYCODE_ESCAPE:
            sapp_request_quit();
            break;
        case SAPP_KEYCODE_SLASH:
            show_debug ^= 1;
            break;
        default:
            break;
    }
}

void game_init() {
    sg_pass_action action{};
    action.colors[0].load_action = SG_LOADACTION_CLEAR;
    action.colors[0].clear_value = {0.2f, 0.3f, 0.3f, 1.0f};
    action.depth.load_action = SG_LOADACTION_CLEAR;
    action.depth.clear_value = 1.0f;
    renderer_init(action);

    if (sg_query_features().separate_buffer_types)
        std::fputs("This backend requires separate vertex and index buffers.\n", stderr);
    else init_cube();

    text_init();


    simgui_desc_t simgui_desc = { };
    simgui_desc.logger.func = lazy_logger;
    simgui_setup(&simgui_desc);
}

void _game_update() {
    if (!cube.pip.id) return;

    const double dt = sapp_frame_duration();
    cube.rotation_x = std::fmod(cube.rotation_x + 60.0f * dt, 360.0f);
    cube.rotation_y = std::fmod(cube.rotation_y + 120.0f * dt, 360.0f);
    cube.params = compute_vsparams(sapp_widthf() / sapp_heightf());

    const int width = sapp_width();
    const int height = sapp_height();
    simgui_new_frame({ width, height, dt, sapp_dpi_scale() });

    const char* backend;
    switch (sg_query_backend()) {
        case SG_BACKEND_METAL_MACOS:
            backend = "Metal";
            break;
        case SG_BACKEND_GLES3 | SG_BACKEND_GLCORE:
            backend = "OpenGL";
            break;
        case SG_BACKEND_D3D11:
            backend = "D3D11";
            break;
        default:
            backend = "Other";
            break;
    }

    sg_frame_stats s = sg_query_stats().prev_frame;
    const uint32_t draws = s.num_draw + s.num_draw_ex;
    const uint32_t copies = s.num_copy_buffer_to_buffer + s.num_copy_buffer_to_image + s.num_copy_image_to_image;
    const uint64_t copy_bytes = (uint64_t)s.size_copy_buffer_to_buffer + s.size_copy_buffer_to_image + s.size_copy_image_to_image;

    gui_new("lazy-debug", {
        .pos = {10, 10},
        .tabs = {
            (GuiTab){
                .name = "sokol-app",
                .text = { 
                    sfmt("Backend: %s", backend), 
                    sfmt("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate),
                    sfmt("w: %d, h: %d, dpi_scale: %.1f", sapp_width(), sapp_height(), sapp_dpi_scale()),
                    sfmt("sapp_frame_duration: %.6f", sapp_frame_duration()),
                },
                .dump = true,
                .dump_desc = { .path = sfmt(".lazysusan/dumps/gui/app_%s.txt", fetch_time()) },
            },
            (GuiTab){
                .name = "sokol-gfx",
                .text = {
                    sfmt("Passes:     %u", s.num_passes),
                    sfmt("Draws:      %u", draws),
                    sfmt("Dispatches: %u", s.num_dispatch),
                    sfmt("Pipelines:  %u", s.num_apply_pipeline),
                    sfmt("Bindings:   %u", s.num_apply_bindings),
                    sfmt("Uniforms:   %u (%.1f KiB)", s.num_apply_uniforms, s.size_apply_uniforms / 1024.f),
                    sfmt("Copies:     %u (%.1f KiB)", copies, copy_bytes / 1024.f)
                },
                .dump = true,
                .dump_desc = { .path = sfmt(".lazysusan/dumps/gui/gfx_%s.txt", fetch_time()) },
            }
        },
        
        .flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize
    });
}

void _game_draw() {
    const bool text_ready = text_precheck();
    if (text_ready) {
        text_begin();

        if (cube.pip.id) {
            text_draw((TextDraw){
                {450, 80},
                32.0f,
                tcol(255, 255, 255),
                "this si epic cod",
                FONT_BOLDPIXELS
            });
        } else {
            text_draw((TextDraw){
                {16, 40},
                20.0f,
                tcol(255, 255, 255),
                "Combined buffers unavailable",
                FONT_BOLDPIXELS
            });
        }

        text_draw((TextDraw){
            {500, 500},
            32.0f,
            tcol(255, 255, 255),
            "Hello, World!",
            FONT_SILVER
        });

        text_flush();
    }

    // the sokol_gfx draw pass, NOTE: simgui_flush() should be called after the
    // last Dear ImGui call, as late in the frame as possible, but before the
    // sokol-gfx render pass which contains simgui_draw()
    simgui_flush();

    sg_pass pass{};
    pass.action = renderer.pass_action;
    pass.swapchain = sglue_swapchain();
    sg_begin_pass(&pass);

    if (cube.pip.id) {
        sg_apply_pipeline(cube.pip);
        sg_apply_bindings(&cube.bind);
        sg_apply_uniforms(UB_cube_vs_params, SG_RANGE(cube.params));
        sg_draw(0, index_count, 1);
    }

    if (text_ready) sgl_draw();

    if (show_debug) simgui_draw();

    sg_end_pass();
    sg_commit();
}

void game_frame() {
    if (sapp_width() <= 0 || sapp_height() <= 0) return;

    _game_update();
    _game_draw();
}

void game_cleanup() {
    text_cleanup();

    if (cube.buffer.id) {
        sg_destroy_pipeline(cube.pip);
        sg_destroy_shader(cube.shader);
        sg_destroy_buffer(cube.buffer);
    }

    cube = Cube{};
    renderer_cleanup();
}

void game_event(const sapp_event* e) {
    poll_keyboard(e, &on_key);

    simgui_handle_event(e);
}
