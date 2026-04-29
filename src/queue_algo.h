#pragma once
#include "static.h"

void QueueEnqueue(AppState& state, int value);
void QueueDequeue(AppState& state);
void QueuePeek(AppState& state);
void QueueClear(AppState& state);