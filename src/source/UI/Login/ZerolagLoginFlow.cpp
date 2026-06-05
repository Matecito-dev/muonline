#include "stdafx.h"
#include "UI/Login/ZerolagLoginFlow.h"

namespace UI::Login
{

void FlowState::ResetToServerSelect()
{
    screen = Screen::ServerSelect;
    connecting = false;
    selectedServerConnectIndex = -1;
    ClearError();
}

void FlowState::BeginLogin(int connectIndex)
{
    selectedServerConnectIndex = connectIndex;
    connecting = true;
    screen = Screen::LoginBox;
    ClearError();
}

void FlowState::CancelLogin()
{
    screen = Screen::ServerSelect;
    connecting = false;
    selectedServerConnectIndex = -1;
    ClearError();
}

void FlowState::SetError(const char* msg)
{
    snprintf(errorMessage, sizeof(errorMessage), "%s", msg);
    hasError = true;
}

void FlowState::ClearError()
{
    errorMessage[0] = '\0';
    hasError = false;
}

}
