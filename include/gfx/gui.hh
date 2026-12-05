//
// Created by Shreejit Murthy on 4/12/2026
//

#pragma once

#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "glm/glm.hpp"

#include <vector>

typedef struct GuiLog {
    const char* path = nullptr;
    int open_depth = -1;
} GuiLog;

typedef struct GuiTab {
    const char* name;
    std::vector<const char*> text;
    bool dump = false;
    GuiLog dump_desc;
} GuiTab;

typedef struct GuiDesc {
    glm::vec2 pos;
    glm::vec2 size;
    std::vector<const char*> text;
    std::vector<GuiTab> tabs;
    bool dump;
    GuiLog dump_desc;
    int flags;
} GuiDesc;

void gui_new(const char* name, GuiDesc desc);
