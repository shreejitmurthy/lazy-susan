//
// Created by Shreejit Murthy on 4/12/2026
//

#include "gfx/gui.hh"

static bool check_zero(glm::vec2 v) {
    return (v == glm::vec2(0.f));
}

void gui_new(const char* name, GuiDesc desc) {
    if (!check_zero(desc.pos))  ImGui::SetNextWindowPos(ImVec2(desc.pos.x, desc.pos.y), ImGuiCond_FirstUseEver);
    if (!check_zero(desc.size)) ImGui::SetNextWindowSize(ImVec2(desc.pos.x, desc.pos.y), ImGuiCond_FirstUseEver);
    ImGui::Begin(name);
    std::vector<const char*> t = desc.text; 
    for (int i = 0; i < (int)t.size(); i++) {
        ImGui::Text("%s", t[i]);
    }
    ImGui::End();
}
