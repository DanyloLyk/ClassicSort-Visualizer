#pragma once
#include "static.h"

void RenderUI(AppState& state);
void AddLog(AppState& state, const std::string& msg, int type = 0, bool detailed = false);
void ApplyTheme();
