//
// Created by Shreejit Murthy on 28/11/2026
//

#pragma once

#include "gfx/renderer.hh"
#include "gfx/text.hh"

#include <glm/gtc/matrix_transform.hpp>

#include "app/input.hh"

#include "shaders/triangle.glsl.h"

static sg_pipeline pip;
static sg_bindings bind;
static triangle_params_t params;

void game_init();
void _game_update();
void _game_draw();
void game_frame();
void game_input();
void game_cleanup();
