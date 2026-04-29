#pragma once
#include "static.h"

// Алгоритми для Однозв'язного списку (Лаба 13)
void ListPushFront(AppState& state, int value);
void ListPushBack(AppState& state, int value);
void ListPopFront(AppState& state);
void ListReverse(AppState& state);
void ListSearch(AppState& state, int target);
void ListClear(AppState& state);
void ListRemoveValue(AppState& state, int target);