#include "stdafx.h"
#include "UI/Theme/ZerolagTheme.h"

namespace UI::Theme
{

void Apply()
{
    ImGui::StyleColorsLight();

    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 4;
    s.FrameRounding = 3;
    s.FrameBorderSize = 1;

    s.Colors[ImGuiCol_WindowBg] = kBg;
    s.Colors[ImGuiCol_ChildBg] = kSurface;
    s.Colors[ImGuiCol_FrameBg] = kSurface;
    s.Colors[ImGuiCol_Text] = kTextPrimary;
    s.Colors[ImGuiCol_TextDisabled] = kTextMuted;
    s.Colors[ImGuiCol_Button] = kAccent;
    s.Colors[ImGuiCol_ButtonHovered] = kAccentHover;
    s.Colors[ImGuiCol_ButtonActive] = kAccentActive;
    s.Colors[ImGuiCol_Border] = kAccentBorder;
    s.Colors[ImGuiCol_CheckMark] = kAccentHover;
    s.Colors[ImGuiCol_Tab] = kAccentDim;
    s.Colors[ImGuiCol_TabSelected] = kAccent;
    s.Colors[ImGuiCol_Header] = kAccent;
    s.Colors[ImGuiCol_HeaderHovered] = kAccentHover;
    s.Colors[ImGuiCol_HeaderActive] = kAccentActive;
    s.Colors[ImGuiCol_PlotHistogram] = kAccent;
}

}
