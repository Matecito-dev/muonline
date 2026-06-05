#pragma once

#include "Network/Server/ServerInfo.h"

namespace UI::Login
{

void RenderServerHeader(float width);

void RenderServerTabs(int& selectedTab);

void RenderServerCard(const CServerInfo& info, int index);

void RenderConnectingMessage(float areaHeight);

void RenderErrorBanner(const char* message, float width);

void RenderLoginForm(char* usernameBuf, int usernameSize,
                     char* passwordBuf, int passwordSize,
                     bool& rememberMe);

void RenderServerInfoLine();

}
