#pragma once

#include "imgui.h"

namespace UI::Theme
{
inline constexpr ImVec4 kAccent{0.133f, 0.773f, 0.369f, 1.0f};
inline constexpr ImVec4 kAccentHover{0.290f, 0.871f, 0.502f, 1.0f};
inline constexpr ImVec4 kAccentActive{0.086f, 0.639f, 0.290f, 1.0f};
inline constexpr ImVec4 kAccentDim{0.133f, 0.773f, 0.369f, 0.1f};
inline constexpr ImVec4 kAccentBorder{0.133f, 0.773f, 0.369f, 0.25f};

inline constexpr ImVec4 kBg{0.96f, 0.96f, 0.94f, 1.0f};
inline constexpr ImVec4 kSurface{1.0f, 1.0f, 1.0f, 1.0f};

inline constexpr ImVec4 kTextPrimary{0.10f, 0.10f, 0.10f, 1.0f};
inline constexpr ImVec4 kTextMuted{0.45f, 0.45f, 0.45f, 1.0f};

inline constexpr ImVec4 kSuccess{0.37f, 0.82f, 0.48f, 1.0f};
inline constexpr ImVec4 kWarning{0.96f, 0.62f, 0.04f, 1.0f};
inline constexpr ImVec4 kDanger{0.94f, 0.27f, 0.27f, 1.0f};
inline constexpr ImVec4 kDangerHover{0.97f, 0.44f, 0.44f, 1.0f};

inline constexpr ImVec4 kCharSelectedBg{0.913f, 0.980f, 0.929f, 1.0f};
inline constexpr ImVec4 kCharSelectedBorder{0.133f, 0.773f, 0.369f, 1.0f};
inline constexpr ImVec4 kCharEmptyText{0.45f, 0.45f, 0.45f, 1.0f};

inline constexpr ImVec4 kPvPColor{0.94f, 0.27f, 0.27f, 1.0f};
inline constexpr ImVec4 kSafeColor{0.133f, 0.773f, 0.369f, 1.0f};

inline constexpr float kCardWidth = 240.0f;
inline constexpr float kCardHeight = 88.0f;
inline constexpr float kCardGap = 16.0f;
inline constexpr float kLoginWidth = 340.0f;
inline constexpr float kLoginHeight = 300.0f;
inline constexpr float kCharSlotWidth = 480.0f;
inline constexpr float kCharSlotHeight = 52.0f;
inline constexpr float kCharSlotSpacing = 6.0f;
inline constexpr float kButtonHeight = 30.0f;
inline constexpr float kButtonWidth = 100.0f;
inline constexpr float kCharListTopY = 180.0f;
inline constexpr int kMaxColumns = 3;
inline constexpr int kMaxVisibleServers = 12;
inline constexpr int kMaxTabs = 21;

inline constexpr const char* kVersionText = "v6.0.3  S6";
inline constexpr const char* kSelectServerText = "Select Server";
inline constexpr const char* kConnectingText = "Connecting to server list...";

inline constexpr const char* kLabelAccount = "ACCOUNT";
inline constexpr const char* kLabelPassword = "PASSWORD";
inline constexpr const char* kLabelRemember = "Remember me?";
inline constexpr const char* kLabelLogin = "Login";
inline constexpr const char* kBtnOk = "OK";
inline constexpr const char* kBtnCancel = "Cancel";
inline constexpr const char* kBtnConnect = "Connect";
inline constexpr const char* kBtnCreate = "Create";
inline constexpr const char* kBtnDelete = "Delete";
inline constexpr const char* kBtnBack = "Back";
inline constexpr const char* kEmptySlot = "+ Empty Slot";
inline constexpr const char* kPvPLabel = "[PvP]";
inline constexpr const char* kSafeLabel = "[Safe]";
inline constexpr const char* kGoldPvPLabel = "[Gold PvP]";
inline constexpr const char* kGoldLabel = "[Gold]";

void Apply();
}
