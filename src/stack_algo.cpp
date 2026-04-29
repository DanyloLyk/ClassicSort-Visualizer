#include "stack_algo.h"
#include "imgui.h"

void StackPush(AppState& state, int value) {
    state.stack_data.push_back(value);
    state.last_action_time = ImGui::GetTime();
    state.logs.push_back({"[Success] Push: Додано " + std::to_string(value) + " на вершину стеку.", 1, false});
}

void StackPop(AppState& state) {
    if (state.stack_data.empty()) {
        state.last_action_time = ImGui::GetTime();
        state.logs.push_back({"[Error] Pop: Стек порожній (Underflow)!", 3, false});
        return;
    }
    int val = state.stack_data.back();
    state.stack_data.pop_back();
    state.last_action_time = ImGui::GetTime();
    state.logs.push_back({"[Success] Pop: Знято " + std::to_string(val) + " з вершини.", 1, false});
}

void StackPeek(AppState& state) {
    if (state.stack_data.empty()) {
        state.last_action_time = ImGui::GetTime();
        state.logs.push_back({"[Error] Peek: Стек порожній!", 3, false});
        return;
    }
    state.last_action_time = ImGui::GetTime();
    state.logs.push_back({"[Info] Peek: На вершині (TOP) зараз число " + std::to_string(state.stack_data.back()), 0, false});
}

void StackClear(AppState& state) {
    state.stack_data.clear();
    state.logs.push_back({"[System] Стек повністю очищено.", 0, false});
}