//
// Created by Shreejit Murthy on 28/11/2026
//

#pragma once

#include "gfx/renderer.hh"
#include "gfx/text.hh"

#include <glm/gtc/matrix_transform.hpp>

#include "app/input.hh"

#include "app/log.hh"

#include "shaders/triangle.glsl.h"
#include "shaders/cube.glsl.h"

struct {
    float rx, ry;
    sg_pipeline pip;
    sg_bindings bind;
    triangle_params_t params;
} state;

cube_vs_params_t compute_vsparams();

void keys(int k);

void game_init();

void _game_update();
void _game_draw();
void game_frame();

void game_event(const sapp_event* e);

void game_cleanup();
