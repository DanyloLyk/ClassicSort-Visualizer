#include "list_algo.h"
#include "imgui.h"
#include <algorithm>

// Хелпер для логів
void ListLog(AppState& state, const std::string& msg, int type = 0, bool detailed = false) {
    state.logs.push_back({msg, type, detailed});
}

void ListPushFront(AppState& state, int value) {
    // Вставка в початок
    state.linked_list.insert(state.linked_list.begin(), value);
    state.active_list_index = 0; 
    state.last_action_time = ImGui::GetTime();
    
    ListLog(state, "[List] Створюємо новий вузол Node(" + std::to_string(value) + ")", 0, true);
    if (state.linked_list.size() > 1) {
        ListLog(state, "[List] Вказівник newNode->next спрямовуємо на поточну голову", 0, true);
    }
    ListLog(state, "[List] Оновлюємо вказівник HEAD на новий вузол", 0, true);
    ListLog(state, "[Success] Додано в початок списку (Push Front): " + std::to_string(value), 1);
}

void ListPushBack(AppState& state, int value) {
    // Вставка в кінець
    state.linked_list.push_back(value);
    state.active_list_index = state.linked_list.size() - 1;
    state.last_action_time = ImGui::GetTime();
    
    ListLog(state, "[List] Створюємо новий вузол Node(" + std::to_string(value) + "), next = nullptr", 0, true);
    if (state.linked_list.size() > 1) {
        ListLog(state, "[List] Проходимо циклом до останнього елемента (хвоста)...", 0, true);
        ListLog(state, "[List] Встановлюємо tail->next на новий вузол", 0, true);
    } else {
        ListLog(state, "[List] Список порожній. Новий вузол стає головою (HEAD).", 0, true);
    }
    ListLog(state, "[Success] Додано в кінець списку (Push Back): " + std::to_string(value), 1);
}

void ListPopFront(AppState& state) {
    if (state.linked_list.empty()) {
        ListLog(state, "[Error] Список порожній! Видаляти нічого.", 3);
        return;
    }
    int val = state.linked_list.front();
    state.linked_list.erase(state.linked_list.begin());
    
    state.active_list_index = -1; 
    state.last_action_time = ImGui::GetTime();
    
    ListLog(state, "[List] Зберігаємо вказівник на другу комірку: temp = head->next", 0, true);
    ListLog(state, "[List] Видаляємо поточну голову: delete head", 0, true);
    ListLog(state, "[List] Оновлюємо голову: head = temp", 0, true);
    ListLog(state, "[Success] Видалено перший елемент (Pop Front): " + std::to_string(val), 1);
}

void ListSearch(AppState& state, int target) {
    ListLog(state, "[Search] Починаємо пошук з HEAD...", 0, true);
    for (size_t i = 0; i < state.linked_list.size(); i++) {
        if (state.linked_list[i] == target) {
            state.active_list_index = i;
            state.last_action_time = ImGui::GetTime();
            ListLog(state, "[Success] Знайдено число " + std::to_string(target) + " на позиції [" + std::to_string(i) + "]", 1);
            return;
        }
        ListLog(state, "[Search] Вузол [" + std::to_string(i) + "] не підходить, переходимо до current = current->next", 2, true);
    }
    state.active_list_index = -1;
    ListLog(state, "[Error] Число " + std::to_string(target) + " не знайдено в списку (досягнуто NULL)", 3);
}

void ListReverse(AppState& state) {
    if (state.linked_list.size() < 2) {
        ListLog(state, "[Error] Замало елементів для реверсу!", 3);
        return;
    }
    std::reverse(state.linked_list.begin(), state.linked_list.end());
    state.active_list_index = -1;
    state.last_action_time = ImGui::GetTime();
    
    ListLog(state, "[List] Ініціалізуємо вказівники: prev = NULL, current = head, next = NULL", 0, true);
    ListLog(state, "[List] У циклі розвертаємо всі вказівники: current->next = prev", 0, true);
    ListLog(state, "[List] Оновлюємо HEAD на останній елемент", 0, true);
    ListLog(state, "[Success] Список успішно розвернуто (Reverse)!", 1);
}

void ListClear(AppState& state) {
    state.linked_list.clear();
    state.active_list_index = -1;
    ListLog(state, "[System] Список повністю очищено та пам'ять звільнено.", 0);
}


void ListRemoveValue(AppState& state, int target) {
    ListLog(state, "[Action] Спроба видалити елемент зі значенням: " + std::to_string(target), 0, true);
    auto it = std::find(state.linked_list.begin(), state.linked_list.end(), target);
    
    if (it != state.linked_list.end()) {
        state.linked_list.erase(it);
        state.active_list_index = -1; // Скидаємо індекс, щоб не підсвічувало сусідній
        state.last_action_time = ImGui::GetTime();
        ListLog(state, "[List] Вказівники перелаштовано, пам'ять вузла звільнено", 0, true);
        ListLog(state, "[Success] Успішно видалено перше входження: " + std::to_string(target), 1);
    } else {
        state.active_list_index = -1;
        state.last_action_time = ImGui::GetTime();
        ListLog(state, "[Error] Елемент " + std::to_string(target) + " не знайдено для видалення.", 3);
    }
}