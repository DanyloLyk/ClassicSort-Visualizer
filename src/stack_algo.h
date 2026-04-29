#pragma once
#include "static.h"

void StackPush(AppState& state, int value);
void StackPop(AppState& state);
void StackPeek(AppState& state);
void StackClear(AppState& state);