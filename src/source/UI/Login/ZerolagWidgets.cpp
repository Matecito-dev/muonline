#include "stdafx.h"
#include "UI/Login/ZerolagWidgets.h"

#include "imgui.h"
#include "UI/Theme/ZerolagTheme.h"
#include "Network/Server/ServerListManager.h"

namespace UI::Login
{

using namespace UI::Theme;

void RenderServerHeader(float width)
{
    ImGui::SetCursorPos(ImVec2(20, 14));
    ImGui::TextColored(UI::Theme::kAccent, "Zerolag");
    ImGui::SameLine();
    ImGui::SetCursorPosX((width - ImGui::CalcTextSize(kSelectServerText).x) / 2);
    ImGui::TextColored(UI::Theme::kTextPrimary, "%s", kSelectServerText);
    ImGui::SameLine();
    ImGui::SetCursorPosX(width - ImGui::CalcTextSize(kVersionText).x - 20.0f);
    ImGui::TextColored(UI::Theme::kTextMuted, "%s", kVersionText);
    ImGui::Separator();
}

void RenderServerTabs(int& selectedTab)
{
    if (!ImGui::BeginTabBar("##tabs"))
        return;

    CServerGroup* pg = nullptr;
    g_ServerListManager->SetFirst();
    int i = 0;
    char lb[64];

    while (g_ServerListManager->GetNext(pg) && i < kMaxTabs)
    {
        WideCharToMultiByte(CP_UTF8, 0, pg->m_szName, -1, lb, 64, nullptr, nullptr);
        if (ImGui::BeginTabItem(lb))
        {
            selectedTab = i;
            ImGui::EndTabItem();
        }
        i++;
    }

    ImGui::EndTabBar();
}

namespace
{

ImVec4 PopulationDotColor(int percent)
{
    if (percent >= 100) return UI::Theme::kDanger;
    if (percent >= 80)  return UI::Theme::kWarning;
    return UI::Theme::kSuccess;
}

}

void RenderServerCard(const CServerInfo& info, int index)
{
    ImGui::PushID(index);

    ImGui::BeginChild("##c", ImVec2(kCardWidth, kCardHeight), true,
                      ImGuiWindowFlags_NoScrollbar);

    char nameBuf[256];
    WideCharToMultiByte(CP_UTF8, 0, info.m_bName, -1, nameBuf, 256,
                        nullptr, nullptr);
    ImGui::Text("%s", nameBuf);

    ImGui::SameLine(kCardWidth - 20);
    ImGui::TextColored(PopulationDotColor(info.m_iPercent), "*");

    const char* typeLabel = kPvPLabel;
    ImVec4 typeColor = UI::Theme::kPvPColor;
    switch (info.m_byNonPvP)
    {
    case 0: typeLabel = kPvPLabel;      typeColor = UI::Theme::kPvPColor;  break;
    case 1: typeLabel = kSafeLabel;     typeColor = UI::Theme::kSafeColor; break;
    case 2: typeLabel = kGoldPvPLabel;  typeColor = UI::Theme::kWarning;   break;
    case 3: typeLabel = kGoldLabel;     typeColor = UI::Theme::kWarning;   break;
    }

    ImGui::TextColored(typeColor, "%s", typeLabel);

    ImGui::SameLine();
    ImGui::TextColored(UI::Theme::kTextMuted, "%d%%", info.m_iPercent);

    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, PopulationDotColor(info.m_iPercent));
    ImGui::ProgressBar(info.m_iPercent / 100.0f, ImVec2(kCardWidth - 16, 4));
    ImGui::PopStyleColor();

    ImGui::EndChild();
    ImGui::PopID();
}

void RenderErrorBanner(const char* message, float width)
{
    if (!message || message[0] == '\0')
        return;

    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.96f, 0.93f, 0.93f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.94f, 0.27f, 0.27f, 0.35f));

    float textW = ImGui::CalcTextSize(message).x + 40;
    float boxW = (width > 0) ? width - 16 : textW;

    ImGui::BeginChild("##err", ImVec2(boxW, 34), true,
                      ImGuiWindowFlags_NoScrollbar);

    ImGui::SetCursorPosY(9);
    ImGui::TextColored(UI::Theme::kDanger, "  !  %s", message);

    ImGui::EndChild();
    ImGui::PopStyleColor(2);

    ImGui::Spacing();
}

void RenderConnectingMessage(float areaHeight)
{
    ImGui::SetCursorPosY(areaHeight * 0.4f);
    ImGui::TextColored(UI::Theme::kTextMuted, "  %s", kConnectingText);
}

void RenderServerInfoLine()
{
    wchar_t ws[MAX_TEXT_LENGTH] = {};
    const wchar_t* fmt = g_ServerListManager->GetNonPVPInfo()
                             ? L"Server: %s (%d)"
                             : L"Non-PvP: %s (%d)";
    mu_swprintf(ws, fmt,
                g_ServerListManager->GetSelectServerName(),
                g_ServerListManager->GetSelectServerIndex());

    char buf[256];
    WideCharToMultiByte(CP_UTF8, 0, ws, -1, buf, 256, nullptr, nullptr);

    ImGui::TextColored(UI::Theme::kAccent, "%s", buf);
    ImGui::SameLine();
    ImGui::TextColored(UI::Theme::kTextMuted, " connected");
    ImGui::Separator();
    ImGui::Spacing();
}

void RenderLoginForm(char* usernameBuf, int usernameSize,
                     char* passwordBuf, int passwordSize,
                     bool& rememberMe)
{
    ImGui::TextColored(UI::Theme::kAccent, "%s", UI::Theme::kLabelAccount);
    ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x);
    ImGui::InputText("##acc", usernameBuf, usernameSize,
                     ImGuiInputTextFlags_AutoSelectAll);
    ImGui::PopItemWidth();

    ImGui::Spacing();

    ImGui::TextColored(UI::Theme::kAccent, "%s", UI::Theme::kLabelPassword);
    ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x);
    ImGui::InputText("##pw", passwordBuf, passwordSize,
                     ImGuiInputTextFlags_Password | ImGuiInputTextFlags_AutoSelectAll);
    ImGui::PopItemWidth();

    ImGui::Spacing();
    ImGui::Checkbox(UI::Theme::kLabelRemember, &rememberMe);
    ImGui::Spacing();
}

}
