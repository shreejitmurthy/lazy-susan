//
// Created by Shreejit Murthy on 24/11/2026
//

#pragma once

#include "text.hh"

#include "sokol/sokol_glue.h"

typedef struct Renderer {
    sg_pass_action pass_action;
} Renderer;

extern Renderer renderer;

void init_renderer(sg_pass_action pa);
void cleanup_renderer();

void lazy_logger(const char* tag, uint32_t log_level, uint32_t log_item, const char* message, uint32_t line_nr, const char* filename, void* user_data);
