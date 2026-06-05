#include "stdafx.h"
#include "UI/ZerolagUI.h"

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_opengl2.h"

#include "UI/Theme/ZerolagTheme.h"
#include "UI/Login/ZerolagWidgets.h"
#include "Core/Utilities/LoadingProgress.h"

#include "Core/Globals/_define.h"
#include "Scenes/SceneCore.h"
#include "Scenes/SceneCommon.h"
#include "Scenes/CharacterScene.h"
#include "Network/Server/WSclient.h"
#include "Network/Server/ServerListManager.h"
#include "Engine/Object/ZzzCharacter.h"
#include "Engine/Object/ZzzInfomation.h"
#include "UI/Legacy/UIMng.h"

bool g_bZerolagActive = false;
extern EGameScene SceneFlag;
extern int LogIn;
extern int HeroKey;
extern wchar_t LogInID[MAX_USERNAME_SIZE + 1];
extern BYTE Version[SIZE_PROTOCOLVERSION], Serial[SIZE_PROTOCOLSERIAL + 1];

ZerolagUI& ZerolagUI::Instance()
{
    static ZerolagUI u;
    return u;
}

void ZerolagUI::Initialize(void* hwnd)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.MouseDrawCursor = true;
    io.Fonts->AddFontDefault();
    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplOpenGL2_Init();
    UI::Theme::Apply();
    m_initialized = true;
}

void ZerolagUI::Shutdown()
{
    if (!m_initialized)
        return;
    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}

void ZerolagUI::ShowError(const char* message)
{
    m_flow.SetError(message);
}

void ZerolagUI::NewFrame()
{
    if (!m_initialized)
        return;

    if (m_frameStarted)
    {
        ImGui::EndFrame();
        m_frameStarted = false;
    }

    bool inZerolagScene = (SceneFlag == LOG_IN_SCENE || SceneFlag == SERVER_LIST_SCENE ||
                           SceneFlag == CHARACTER_SCENE || SceneFlag == LOADING_SCENE);

    if (inZerolagScene)
    {
        ImGui_ImplOpenGL2_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        extern bool InputEnable;
        extern int g_iKeyPadEnable;
        g_iKeyPadEnable = 0;
        InputEnable = false;
        g_bZerolagActive = true;
        m_frameStarted = true;
    }
    else
    {
        g_bZerolagActive = false;
    }
}

void ZerolagUI::HideLegacyLoginWindows()
{
    CUIMng& ui = CUIMng::Instance();
    ui.HideWin(&ui.m_ServerSelWin);
    ui.HideWin(&ui.m_LoginWin);
}

void ZerolagUI::RenderServerSelect()
{
    ImGuiIO& io = ImGui::GetIO();
    float W = io.DisplaySize.x;
    float H = io.DisplaySize.y;

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(W, H));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("##srv", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);

    UI::Login::RenderServerHeader(W);

    UI::Login::RenderErrorBanner(m_flow.errorMessage, W);

    int nGroups = g_ServerListManager->GetServerGroupSize();
    if (nGroups == 0)
    {
        UI::Login::RenderConnectingMessage(H);
        ImGui::End();
        ImGui::PopStyleVar(2);
        return;
    }

    UI::Login::RenderServerTabs(m_flow.selectedTab);

    CServerGroup* pg =
        g_ServerListManager->GetServerGroupByIterIndex(m_flow.selectedTab);
    if (!pg)
    {
        ImGui::End();
        ImGui::PopStyleVar(2);
        return;
    }

    float cw = UI::Theme::kCardWidth;
    float ch = UI::Theme::kCardHeight;
    float gap = UI::Theme::kCardGap;
    int cols = UI::Theme::kMaxColumns;
    pg->SetFirst();
    CServerInfo* pi = nullptr;
    int idx = 0;
    int count = pg->GetServerSize();

    float gridW = (count < cols ? count : cols) * cw + ((count < cols ? count : cols) - 1) * gap;
    float baseX = (W - gridW) * 0.5f;
    float baseY = ImGui::GetCursorPosY() + 8.0f;

    while (pg->GetNext(pi) && idx < UI::Theme::kMaxVisibleServers)
    {
        int r = idx / cols;
        int c = idx % cols;

        float x = baseX + c * (cw + gap);
        float y = baseY + r * (ch + gap);

        ImGui::SetCursorPos(ImVec2(x, y));

        UI::Login::RenderServerCard(*pi, idx);

        if (ImGui::IsItemHovered() && ImGui::IsMouseClicked(0) &&
            pi->m_iPercent < 100)
        {
            SocketClient->ToConnectServer()->SendConnectionInfoRequest(
                static_cast<uint16_t>(pi->m_iConnectIndex));
            g_ServerListManager->SetSelectServerInfo(
                pg->m_szName, pi->m_iIndex, pi->m_byNonPvP);
            m_flow.BeginLogin(pi->m_iConnectIndex);
        }

        idx++;
    }

    ImGui::End();
    ImGui::PopStyleVar(2);
}

void ZerolagUI::RenderLoginBox()
{
    ImGuiIO& io = ImGui::GetIO();
    float W = io.DisplaySize.x;
    float H = io.DisplaySize.y;
    float ww = UI::Theme::kLoginWidth;
    float wh = UI::Theme::kLoginHeight + (m_flow.hasError ? 46.0f : 0.0f);

    ImGui::SetNextWindowPos(ImVec2((W - ww) / 2, (H - wh) * 0.45f));
    ImGui::SetNextWindowSize(ImVec2(ww, wh));
    ImGui::Begin("##login", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

    ImGui::TextColored(UI::Theme::kTextPrimary, "%s", UI::Theme::kLabelLogin);
    ImGui::NewLine();

    UI::Login::RenderServerInfoLine();

    if (m_flow.hasError)
        UI::Login::RenderErrorBanner(m_flow.errorMessage, 0.0f);

    UI::Login::RenderLoginForm(m_flow.username, sizeof(m_flow.username),
                               m_flow.password, sizeof(m_flow.password),
                               m_flow.rememberMe);

    if (m_flow.hasError && ImGui::IsItemEdited())
        m_flow.ClearError();

    bool connected = (CurrentProtocolState == RECEIVE_JOIN_SERVER_SUCCESS);

    if (!connected)
    {
        ImGui::Spacing();
        ImGui::TextColored(UI::Theme::kTextMuted, "  Connecting to server...");
    }

    float bw = (ImGui::GetContentRegionAvail().x - 12) / 2;

    if (ImGui::Button(UI::Theme::kBtnOk, ImVec2(bw, UI::Theme::kButtonHeight)) && connected)
    {
        m_flow.ClearError();

        wchar_t wu[64] = {}, wp[64] = {};
        MultiByteToWideChar(CP_UTF8, 0, m_flow.username, -1, wu, 64);
        MultiByteToWideChar(CP_UTF8, 0, m_flow.password, -1, wp, 64);

        if (wcslen(wu) > 0 && wcslen(wp) > 0 &&
            CurrentProtocolState == RECEIVE_JOIN_SERVER_SUCCESS &&
            SocketClient != nullptr)
        {
            LogIn = 1;
            wcscpy(LogInID, wu);
            CurrentProtocolState = REQUEST_LOG_IN;
            SocketClient->ToGameServer()->SendLogin(wu, wp, Version, Serial);
        }
    }

    ImGui::SameLine(0, 12);

    ImGui::PushStyleColor(ImGuiCol_Button, UI::Theme::kDanger);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, UI::Theme::kDangerHover);
    if (ImGui::Button(UI::Theme::kBtnCancel,
                      ImVec2(bw, UI::Theme::kButtonHeight)))
    {
        LogIn = 0;
        CurrentProtocolState = REQUEST_JOIN_SERVER;
        CreateSocket(szServerIpAddress, g_ServerPort);
        m_flow.CancelLogin();
        HeroKey = 0;
    }
    ImGui::PopStyleColor(2);

    ImGui::End();
}

void ZerolagUI::RenderCharacterSelect()
{
    ImGuiIO& io = ImGui::GetIO();
    float W = io.DisplaySize.x;
    float H = io.DisplaySize.y;

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(W, H));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
    ImGui::Begin("##chars", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoBackground);

    char inf[128];
    wchar_t wi[128];
    wcscpy(wi, g_ServerListManager->GetSelectServerName());
    wcsncat(wi, L"\n", 1);
    wcsncat(wi, LogInID, MAX_USERNAME_SIZE);
    WideCharToMultiByte(CP_UTF8, 0, wi, -1, inf, 128, nullptr, nullptr);

    ImGui::SetCursorPos(ImVec2(W - 170, 10));
    ImGui::TextColored(UI::Theme::kAccent, inf);

    float baseY = UI::Theme::kCharListTopY;
    float slotW = UI::Theme::kCharSlotWidth;
    float slotH = UI::Theme::kCharSlotHeight;
    float spacing = UI::Theme::kCharSlotSpacing;

    for (int i = 0; i < MAX_CHARACTERS_PER_ACCOUNT; i++)
    {
        CHARACTER& ch = CharactersClient[i];
        bool occ = ch.Object.Live != 0;
        bool sel = (i == SelectedHero);

        char lb[64];
        if (occ)
        {
            char nm[32];
            WideCharToMultiByte(CP_UTF8, 0, ch.ID, -1, nm, 32, nullptr, nullptr);
            snprintf(lb, 64, "%s##s%d", nm, i);
        }
        else
        {
            snprintf(lb, 64, "%s##s%d", UI::Theme::kEmptySlot, i);
        }

        float slotX = (W - slotW) * 0.5f;
        ImGui::SetCursorPos(ImVec2(slotX, baseY + i * (slotH + spacing)));

        if (sel)
        {
            ImGui::PushStyleColor(ImGuiCol_ChildBg, UI::Theme::kCharSelectedBg);
            ImGui::PushStyleColor(ImGuiCol_Border, UI::Theme::kCharSelectedBorder);
        }
        else
        {
            ImGui::PushStyleColor(ImGuiCol_ChildBg,
                                  ImVec4(0.05f, 0.05f, 0.05f, 0.75f));
        }

        ImGui::BeginChild(lb, ImVec2(slotW, slotH), true,
                          ImGuiWindowFlags_NoScrollbar);

        if (occ)
        {
            char nm[32];
            WideCharToMultiByte(CP_UTF8, 0, ch.ID, -1, nm, 32, nullptr, nullptr);
            ImGui::SetCursorPosY(6);
            ImGui::TextColored(UI::Theme::kAccent, "  %s", nm);
            ImGui::SameLine(120);
            ImGui::TextColored(UI::Theme::kAccentHover, "Lv %d", ch.Level);
            ImGui::SameLine(230);
            ImGui::TextColored(UI::Theme::kTextMuted, "%s",
                               ch.Class == CLASS_WIZARD ? "Dark Wizard" :
                               ch.Class == CLASS_KNIGHT ? "Dark Knight" :
                               ch.Class == CLASS_ELF ? "Elf" :
                               ch.Class == CLASS_DARK ? "Magic Gladiator" :
                               ch.Class == CLASS_DARK_LORD ? "Dark Lord" :
                               ch.Class == CLASS_SUMMONER ? "Summoner" :
                               ch.Class == CLASS_RAGEFIGHTER ? "Rage Fighter" : "");
        }
        else
        {
            ImGui::SetCursorPosY(14);
            ImGui::TextColored(UI::Theme::kCharEmptyText, "  %s", UI::Theme::kEmptySlot);
        }

        if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(0) && occ)
            SelectedHero = i;

        ImGui::EndChild();
        ImGui::PopStyleColor();
    }

    float barY = H - 55;
    float btnW = UI::Theme::kButtonWidth;
    float btnCenterX = (W - btnW * 3 - 12) * 0.5f;

    ImGui::SetCursorPos(ImVec2(btnCenterX, barY));

    bool hasSel = SelectedHero >= 0 &&
                  SelectedHero < MAX_CHARACTERS_PER_ACCOUNT &&
                  CharactersClient[SelectedHero].Object.Live != 0;

    if (ImGui::Button(UI::Theme::kBtnConnect,
                      ImVec2(btnW, UI::Theme::kButtonHeight)) &&
        hasSel)
    {
        ::StartGame();
    }

    ImGui::SameLine(0, 6);
    ImGui::Button(UI::Theme::kBtnCreate,
                  ImVec2(btnW, UI::Theme::kButtonHeight));
    ImGui::SameLine(0, 6);

    ImGui::PushStyleColor(ImGuiCol_Button, UI::Theme::kDanger);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, UI::Theme::kDangerHover);
    ImGui::Button(UI::Theme::kBtnDelete,
                  ImVec2(btnW, UI::Theme::kButtonHeight));
    ImGui::PopStyleColor(2);

    ImGui::SetCursorPos(ImVec2(W - btnW - 20, barY));

    if (ImGui::Button(UI::Theme::kBtnBack,
                      ImVec2(btnW, UI::Theme::kButtonHeight)))
    {
        m_flow.ResetToServerSelect();
        HeroKey = 0;
        SceneFlag = LOG_IN_SCENE;
    }

    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);
}

void ZerolagUI::RenderLoadingScreen()
{
    ImGuiIO& io = ImGui::GetIO();
    float W = io.DisplaySize.x;
    float H = io.DisplaySize.y;

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(W, H));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("##loading", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);

    float centerY = H * 0.42f;
    ImGui::SetCursorPos(ImVec2(0, centerY));

    ImGui::SetCursorPosX((W - ImGui::CalcTextSize("Zerolag").x) / 2);
    ImGui::TextColored(UI::Theme::kAccent, "Zerolag");

    auto& lp = Core::LoadingProgress::Instance();
    if (lp.IsActive())
    {
        float barW = W * 0.4f;
        float barX = (W - barW) / 2;

        ImGui::SetCursorPos(ImVec2(barX, ImGui::GetCursorPosY() + 14));
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, UI::Theme::kAccent);
        ImGui::ProgressBar(lp.GetFraction(), ImVec2(barW, 6));
        ImGui::PopStyleColor();

        ImGui::SetCursorPosX(
            (W - ImGui::CalcTextSize(lp.GetLabel()).x) / 2);
        ImGui::TextColored(UI::Theme::kTextMuted, "%s", lp.GetLabel());
    }
    else
    {
        ImGui::SetCursorPosX(
            (W - ImGui::CalcTextSize("Loading...").x) / 2);
        ImGui::TextColored(UI::Theme::kTextMuted, "Loading...");
    }

    ImGui::End();
    ImGui::PopStyleVar(2);
}

void ZerolagUI::Render()
{
    if (!m_initialized)
        return;

    if (!g_bZerolagActive)
    {
        if (m_frameStarted)
        {
            m_frameStarted = false;
            ImGui::Render();
            ImGuiIO& io = ImGui::GetIO();
            glViewport(0, 0, static_cast<int>(io.DisplaySize.x),
                       static_cast<int>(io.DisplaySize.y));
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            glOrtho(0, io.DisplaySize.x, io.DisplaySize.y, 0, -1, 1);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
        }
        return;
    }

    extern bool& EnableMainRender;
    EnableMainRender = (SceneFlag == CHARACTER_SCENE);

    static bool s_firstRender = true;
    if (s_firstRender && SceneFlag == LOG_IN_SCENE)
    {
        m_flow.ResetToServerSelect();
        s_firstRender = false;
    }

    bool showSrv = false;
    bool showLogin = false;
    bool showChar = false;
    bool showLoading = false;

    switch (SceneFlag)
    {
    case SERVER_LIST_SCENE:
        showSrv = true;
        break;
    case LOG_IN_SCENE:
        showSrv = (m_flow.screen == UI::Login::Screen::ServerSelect);
        showLogin = (m_flow.screen == UI::Login::Screen::LoginBox);
        break;
    case CHARACTER_SCENE:
        showChar = true;
        break;
    case LOADING_SCENE:
        showLoading = true;
        break;
    default:
        break;
    }

    if (showSrv || showLogin || showLoading)
    {
        glClearColor(UI::Theme::kBg.x, UI::Theme::kBg.y, UI::Theme::kBg.z,
                     UI::Theme::kBg.w);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    if (showSrv)
    {
        HideLegacyLoginWindows();
        RenderServerSelect();
    }
    if (showLogin)
    {
        HideLegacyLoginWindows();
        RenderLoginBox();
    }
    if (showChar)
    {
        CUIMng::Instance().HideWin(&CUIMng::Instance().m_CharSelMainWin);
        RenderCharacterSelect();
    }
    if (showLoading)
    {
        RenderLoadingScreen();
    }

    ImGui::Render();
    m_frameStarted = false;
    ImGuiIO& io = ImGui::GetIO();
    glViewport(0, 0, static_cast<int>(io.DisplaySize.x),
               static_cast<int>(io.DisplaySize.y));
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, io.DisplaySize.x, io.DisplaySize.y, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
}
