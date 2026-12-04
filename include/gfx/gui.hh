//
// Created by Shreejit Murthy on 4/12/2026
//

#pragma once

#include "imgui/imgui.h"
#include "glm/glm.hpp"

#include <vector>

typedef struct GuiDesc {
    glm::vec2 pos;
    glm::vec2 size;
    std::vector<const char*> text;
} GuiDesc;

void gui_new(const char* name, GuiDesc desc);
