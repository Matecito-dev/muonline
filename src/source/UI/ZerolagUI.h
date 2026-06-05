#pragma once

#include "UI/Login/ZerolagLoginFlow.h"

class ZerolagUI
{
public:
    static ZerolagUI& Instance();

    void Initialize(void* hwnd);
    void NewFrame();
    void Render();
    void Shutdown();
    void ShowError(const char* message);

private:
    ZerolagUI() = default;

    void RenderServerSelect();
    void RenderLoginBox();
    void RenderCharacterSelect();
    void RenderLoadingScreen();

    void HideLegacyLoginWindows();

    bool m_initialized = false;
    bool m_frameStarted = false;
    UI::Login::FlowState m_flow;
};
