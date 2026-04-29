#pragma once
#include "static.h"

// Допоміжна функція для логів (щоб не писати довгі push_back)
void HashLog(AppState& state, const std::string& msg, int type = 0, bool detailed = false);

// Базові операції
void ClearHash(AppState& state);
int HashFunction(int key, int size);

// Відкрита адресація (Квадратичне пробування)
void HashInsertOpen(AppState& state, int key);
void HashSearchOpen(AppState& state, int key);
void HashRemoveOpen(AppState& state, int key);

// Метод ланцюжків
void HashInsertChain(AppState& state, int key);
void HashSearchChain(AppState& state, int key);
void HashRemoveChain(AppState& state, int key);

// Універсальні обгортки (які викликаються з ui.cpp)
void HashInsert(AppState& state);
void HashSearch(AppState& state);
void HashRemove(AppState& state);