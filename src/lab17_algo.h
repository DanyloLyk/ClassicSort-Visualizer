#pragma once
#include "static.h"

void PQueuePush(AppState& state, int value, int priority);
void PQueuePop(AppState& state);
void DequePushFront(AppState& state, int value);
void DequePushBack(AppState& state, int value);
void DequePopFront(AppState& state);
void DequePopBack(AppState& state);
void Lab17Clear(AppState& state);