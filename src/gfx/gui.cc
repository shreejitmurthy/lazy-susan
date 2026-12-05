//
// Created by Shreejit Murthy on 4/12/2026
//

#include "gfx/gui.hh"

#include "imgui/imgui.h"

static bool check_zero(glm::vec2 v) {
    return (v == glm::vec2(0.f));
}

static void loop_text(std::vector<const char*> v) {
    if (v.size() != 0) {
        for (int i = 0; i < (int)v.size(); i++) {
            ImGui::Text("%s", v[i]);
        }
    }
}

void gui_new(const char* name, GuiDesc desc) {
    ImGui::SetNextWindowFlags(desc.flags, true);
    if (!check_zero(desc.pos))  ImGui::SetNextWindowPos(ImVec2(desc.pos.x, desc.pos.y), ImGuiCond_FirstUseEver);
    if (!check_zero(desc.size)) ImGui::SetNextWindowSize(ImVec2(desc.pos.x, desc.pos.y), ImGuiCond_FirstUseEver);
    ImGui::Begin(name);
    loop_text(desc.text);
    if (desc.tabs.size() != 0) {
        ImGui::BeginTabBar("TabBarTODOUnique", ImGuiTabBarFlags_None);
        for (auto& t : desc.tabs) {
            if (ImGui::BeginTabItem(t.name)) {
                loop_text(t.text);
                ImGui::EndTabItem();
            }
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}
