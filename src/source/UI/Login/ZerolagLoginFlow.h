#pragma once

#include <cstdint>

namespace UI::Login
{

enum class Screen : int
{
    ServerSelect = 0,
    LoginBox = 1,
    CharacterSelect = 2
};

struct FlowState
{
    Screen screen = Screen::ServerSelect;
    int selectedTab = 0;
    int scrollOffset = 0;
    char username[64] = {};
    char password[64] = {};
    bool rememberMe = false;
    int selectedServerConnectIndex = -1;
    bool connecting = false;
    char errorMessage[256] = {};
    bool hasError = false;

    void ResetToServerSelect();
    void BeginLogin(int connectIndex);
    void CancelLogin();
    void SetError(const char* msg);
    void ClearError();
};

}
