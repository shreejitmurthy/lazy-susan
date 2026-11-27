//
// Created by Shreejit Murthy on 28/11/2026
//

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

void game_init() {
    init_renderer((sg_pass_action){
        .colors[0].load_action = SG_LOADACTION_CLEAR,
        .colors[0].clear_value = { 0.2f, 0.3f, 0.3f, 1.0f }
    });

    // zero the z
    float vertices[] = {
        // positions          // colors
         0.0f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f, 1.0f,
         0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f, 1.0f
    };

    sg_buffer_desc buf_desc{};
    buf_desc.data = SG_RANGE(vertices);
    buf_desc.label = "vertex-buffer";
    state.bind.vertex_buffers[0] = sg_make_buffer(&buf_desc);

    sg_shader shd = sg_make_shader(triangle_main_shader_desc(sg_query_backend()));

    sg_pipeline_desc pip_desc{};
    pip_desc.shader = shd,
    pip_desc.layout.attrs[ATTR_triangle_main_position].format = SG_VERTEXFORMAT_FLOAT3;
    pip_desc.layout.attrs[ATTR_triangle_main_color0].format = SG_VERTEXFORMAT_FLOAT4;
    pip_desc.label = "triangle-pipeline";

    state.pip = sg_make_pipeline(&pip_desc);

    state.params.mvp = glm::mat4(1.f);

    init_text();
}

void _game_update() {
    if (!precheck_text()) {
        return;
    }

    static float yaw = 0.0f;
    
    // const float dt = static_cast<float>(sapp_frame_duration());
    
    const float aspect = sapp_widthf() / sapp_heightf();
    
    const glm::vec3 camera_pos(0.0f, 0.0f, 3.0f);
    
    const glm::vec3 camera_front(
        std::sin(yaw),
        0.0f,
        -std::cos(yaw)
    );
    
    const glm::mat4 model = glm::mat4(1.0f);
    
    const glm::mat4 view = glm::lookAt(
        camera_pos,
        camera_pos + camera_front,
        glm::vec3(0.0f, 1.0f, 0.0f)
    );
    
    const glm::mat4 projection = glm::perspectiveRH_ZO(
        glm::radians(60.0f),
        aspect,
        0.1f,
        100.0f
    );
    
    state.params.mvp = projection * view * model;
}

void _game_draw() {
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

    sg_apply_pipeline(state.pip);
    sg_apply_bindings(&state.bind);
    sg_apply_uniforms(UB_triangle_params, SG_RANGE(state.params));
    sg_draw(0, 3, 1);

    sgl_draw();

    sg_end_pass();
    sg_commit();
}

void game_frame() {
    _game_update();
    _game_draw();
}

void game_cleanup() {
    cleanup_text();
    cleanup_renderer();
}

void game_event(const sapp_event *e) {
    poll_keyboard(e, &keys);
}
