#include "queue_algo.h"
#include "imgui.h"

void QueueEnqueue(AppState& state, int value) {
    state.queue_data.push_back(value);
    state.last_action_time = ImGui::GetTime();
    state.logs.push_back({"[Success] Enqueue: Додано " + std::to_string(value) + " в кінець черги (Rear).", 1, false});
}

void QueueDequeue(AppState& state) {
    if (state.queue_data.empty()) {
        state.last_action_time = ImGui::GetTime();
        state.logs.push_back({"[Error] Dequeue: Черга порожня (Underflow)!", 3, false});
        return;
    }
    int val = state.queue_data.front();
    state.queue_data.erase(state.queue_data.begin());
    state.last_action_time = ImGui::GetTime();
    state.logs.push_back({"[Success] Dequeue: Видалено " + std::to_string(val) + " з початку черги (Front).", 1, false});
}

void QueuePeek(AppState& state) {
    if (state.queue_data.empty()) {
        state.last_action_time = ImGui::GetTime();
        state.logs.push_back({"[Error] Peek: Черга порожня!", 3, false});
        return;
    }
    state.last_action_time = ImGui::GetTime();
    state.logs.push_back({"[Info] Peek: На початку черги (Front) зараз число " + std::to_string(state.queue_data.front()), 0, false});
}

void QueueClear(AppState& state) {
    state.queue_data.clear();
    state.logs.push_back({"[System] Чергу повністю очищено.", 0, false});
}