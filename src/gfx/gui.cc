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

    if (!desc.tabs.empty() && ImGui::BeginTabBar("TabBarTODOUnique")) {
        for (const GuiTab& tab : desc.tabs) {
            if (!ImGui::BeginTabItem(tab.name)) continue;
    
            bool dump_now = false;
            if (tab.dump) {
                const char* path = tab.dump_desc.path;
                if (path && path[0] != '\0') dump_now = ImGui::Button("Dump to file");
                else ImGui::TextDisabled("No dump path configured.");
            }
    
            if (dump_now) ImGui::LogToFile(tab.dump_desc.open_depth, tab.dump_desc.path);
    
            loop_text(tab.text);
    
            if (dump_now) ImGui::LogFinish();
    
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    
    ImGui::End();
}
