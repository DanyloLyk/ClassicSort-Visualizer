#include "lab17_algo.h"
#include "imgui.h"

// ================= ПРІОРИТЕТНА ЧЕРГА =================
void PQueuePush(AppState& state, int value, int priority) {
    state.last_action_time = ImGui::GetTime();
    
    // Шукаємо правильне місце (найвищі пріоритети спереду)
    auto it = state.pqueue_data.begin();
    int index = 0;
    while (it != state.pqueue_data.end() && it->priority >= priority) {
        it++; index++;
    }
    
    state.pqueue_data.insert(it, {value, priority});
    state.active_list_index = index;
    
    state.logs.push_back({"[List] Обхід списку: шукаємо позицію після пріоритетів >= " + std::to_string(priority), 0, true});
    state.logs.push_back({"[Success] P-Queue: Додано " + std::to_string(value) + " (Пріоритет: " + std::to_string(priority) + ")", 1, false});
}

void PQueuePop(AppState& state) {
    if (state.pqueue_data.empty()) {
        state.logs.push_back({"[Error] Пріоритетна черга порожня!", 3, false}); return;
    }
    state.last_action_time = ImGui::GetTime();
    int v = state.pqueue_data.front().value;
    state.pqueue_data.erase(state.pqueue_data.begin());
    
    state.active_list_index = 0; // Підсвітимо місце видалення
    state.logs.push_back({"[List] Видаляємо голову списку (елемент з найвищим пріоритетом)", 0, true});
    state.logs.push_back({"[Success] P-Queue: Вилучено " + std::to_string(v), 1, false});
}

// ================= ДВОБІЧНА ЧЕРГА (ДЕК) =================
void DequePushFront(AppState& state, int value) {
    state.last_action_time = ImGui::GetTime();
    state.deque_data.insert(state.deque_data.begin(), value);
    state.active_list_index = 0;
    state.logs.push_back({"[Success] Дек: Додано " + std::to_string(value) + " в ПОЧАТОК (Front)", 1, false});
}

void DequePushBack(AppState& state, int value) {
    state.last_action_time = ImGui::GetTime();
    state.deque_data.push_back(value);
    state.active_list_index = state.deque_data.size() - 1;
    state.logs.push_back({"[Success] Дек: Додано " + std::to_string(value) + " в КІНЕЦЬ (Back)", 1, false});
}

void DequePopFront(AppState& state) {
    if (state.deque_data.empty()) { state.logs.push_back({"[Error] Дек порожній!", 3, false}); return; }
    state.last_action_time = ImGui::GetTime();
    int v = state.deque_data.front();
    state.deque_data.erase(state.deque_data.begin());
    state.active_list_index = 0;
    state.logs.push_back({"[Success] Дек: Вилучено " + std::to_string(v) + " з ПОЧАТКУ", 1, false});
}

void DequePopBack(AppState& state) {
    if (state.deque_data.empty()) { state.logs.push_back({"[Error] Дек порожній!", 3, false}); return; }
    state.last_action_time = ImGui::GetTime();
    int v = state.deque_data.back();
    state.deque_data.pop_back();
    state.active_list_index = state.deque_data.size(); 
    state.logs.push_back({"[Success] Дек: Вилучено " + std::to_string(v) + " з КІНЦЯ", 1, false});
}

void Lab17Clear(AppState& state) {
    state.pqueue_data.clear();
    state.deque_data.clear();
    state.logs.push_back({"[System] Структури Лаби 17 очищено.", 0, false});
}