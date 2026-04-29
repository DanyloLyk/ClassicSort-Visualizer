#include "hash_algo.h"
#include "imgui.h" // Для ImGui::GetTime()
#include <cmath>
#include <algorithm>

// --- ДОПОМІЖНА ФУНКЦІЯ ЛОГІВ ---
void HashLog(AppState& state, const std::string& msg, int type, bool detailed) {
    state.logs.push_back({msg, type, detailed});
}

// --- ОЧИЩЕННЯ ТАБЛИЦЬ ---
void ClearHash(AppState& state) {
    state.hash_open_table.assign(state.hash_table_size, 0);
    state.hash_open_used.assign(state.hash_table_size, false);
    
    state.hash_chain_table.clear();
    state.hash_chain_table.resize(state.hash_table_size);
    
    state.hash_collision_count = 0;
    state.active_hash_index = -1;
    
    HashLog(state, "[System] Хеш-таблицю очищено. Розмір: " + std::to_string(state.hash_table_size), 0);
}

// --- МУЛЬТИПЛІКАТИВНА ХЕШ-ФУНКЦІЯ ---
int HashFunction(int key, int size) {
    const double A = 0.6180339887; // Золотий перетин
    double kA = std::abs(key) * A;
    double frac = kA - std::floor(kA);
    return (int)(size * frac);
}

// ==========================================
// --- ВІДКРИТА АДРЕСАЦІЯ (Квадратична) ---
// ==========================================
void HashInsertOpen(AppState& state, int key) {
    int h = HashFunction(key, state.hash_table_size);
    HashLog(state, "[Hash] Обчислено базовий індекс для " + std::to_string(key) + ": " + std::to_string(h), 0, true);

    for (int i = 0; i < state.hash_table_size; i++) {
        // Квадратичне пробування: (h + i^2) % size
        int idx = (h + i * i) % state.hash_table_size;

        if (!state.hash_open_used[idx]) {
            state.hash_open_table[idx] = key;
            state.hash_open_used[idx] = true;
            
            state.active_hash_index = idx;
            state.last_action_time = ImGui::GetTime(); // Запускаємо анімацію пульсу
            
            HashLog(state, "[Insert] Успішно вставлено число " + std::to_string(key) + " в слот [" + std::to_string(idx) + "]", 1);
            return;
        }

        // Якщо слот зайнятий
        state.hash_collision_count++;
        HashLog(state, "[Collision] Слот [" + std::to_string(idx) + "] зайнятий! Шукаємо далі...", 2, true);
    }

    HashLog(state, "[Error] Таблиця переповнена! Неможливо вставити " + std::to_string(key), 3);
}

void HashSearchOpen(AppState& state, int key) {
    int h = HashFunction(key, state.hash_table_size);
    HashLog(state, "[Search] Шукаємо число " + std::to_string(key) + " починаючи з індексу " + std::to_string(h), 0, true);

    for (int i = 0; i < state.hash_table_size; i++) {
        int idx = (h + i * i) % state.hash_table_size;

        if (state.hash_open_used[idx] && state.hash_open_table[idx] == key) {
            state.active_hash_index = idx;
            state.last_action_time = ImGui::GetTime();
            HashLog(state, "[Success] Число " + std::to_string(key) + " знайдено в слоті [" + std::to_string(idx) + "]", 1);
            return;
        }
        HashLog(state, "[Search] Перевірка слоту [" + std::to_string(idx) + "]. Крок: " + std::to_string(i+1), 2, true);
    }
    
    // Якщо не знайшли - підсвічуємо базовий слот червоним
    state.active_hash_index = h;
    state.last_action_time = ImGui::GetTime();
    HashLog(state, "[Error] Число " + std::to_string(key) + " не знайдено (перевірено всі можливі варіанти)", 3);
}

void HashRemoveOpen(AppState& state, int key) {
    int h = HashFunction(key, state.hash_table_size);
    
    for (int i = 0; i < state.hash_table_size; i++) {
        int idx = (h + i * i) % state.hash_table_size;

        if (state.hash_open_used[idx] && state.hash_open_table[idx] == key) {
            state.hash_open_used[idx] = false; 
            state.hash_open_table[idx] = 0;
            state.active_hash_index = idx;
            state.last_action_time = ImGui::GetTime();
            
            HashLog(state, "[Success] Число " + std::to_string(key) + " успішно видалено зі слоту [" + std::to_string(idx) + "]", 1);
            return;
        }
    }
    
    state.active_hash_index = h;
    state.last_action_time = ImGui::GetTime();
    HashLog(state, "[Error] Неможливо видалити: число " + std::to_string(key) + " не знайдено.", 3);
}

// ==========================================
// --- МЕТОД ЛАНЦЮЖКІВ (Списки) ---
// ==========================================
void HashInsertChain(AppState& state, int key) {
    int idx = HashFunction(key, state.hash_table_size);
    HashLog(state, "[Hash] Обчислено індекс для " + std::to_string(key) + ": " + std::to_string(idx), 0, true);

    if (!state.hash_chain_table[idx].empty()) {
        state.hash_collision_count++;
        HashLog(state, "[Collision] Колізія в слоті [" + std::to_string(idx) + "]. Додаємо в ланцюжок.", 2, true);
    }

    state.hash_chain_table[idx].push_back(key);
    state.active_hash_index = idx;
    state.last_action_time = ImGui::GetTime();
    
    HashLog(state, "[Insert] Вставлено " + std::to_string(key) + " в ланцюжок [" + std::to_string(idx) + "]", 1);
}

void HashSearchChain(AppState& state, int key) {
    int idx = HashFunction(key, state.hash_table_size);
    HashLog(state, "[Search] Перевіряємо ланцюжок слоту [" + std::to_string(idx) + "]", 0, true);

    auto& chain = state.hash_chain_table[idx];
    for (size_t i = 0; i < chain.size(); i++) {
        if (chain[i] == key) {
            state.active_hash_index = idx; 
            state.last_action_time = ImGui::GetTime();
            HashLog(state, "[Success] Число " + std::to_string(key) + " знайдено (позиція " + std::to_string(i) + " у ланцюжку)", 1);
            return;
        }
    }
    
    state.active_hash_index = idx; 
    state.last_action_time = ImGui::GetTime();
    HashLog(state, "[Error] Число " + std::to_string(key) + " відсутнє в ланцюжку [" + std::to_string(idx) + "]", 3);
}

void HashRemoveChain(AppState& state, int key) {
    int idx = HashFunction(key, state.hash_table_size);
    auto& chain = state.hash_chain_table[idx];

    auto it = std::find(chain.begin(), chain.end(), key);
    if (it != chain.end()) {
        chain.erase(it);
        state.active_hash_index = idx;
        state.last_action_time = ImGui::GetTime();
        HashLog(state, "[Success] Число " + std::to_string(key) + " успішно видалено з ланцюжка [" + std::to_string(idx) + "]", 1);
    } else {
        state.active_hash_index = idx;
        state.last_action_time = ImGui::GetTime();
        HashLog(state, "[Error] Неможливо видалити: число " + std::to_string(key) + " не знайдено.", 3);
    }
}

// ==========================================
// --- УНІВЕРСАЛЬНІ ОБГОРТКИ ДЛЯ UI ---
// ==========================================
void HashInsert(AppState& state) {
    if (state.hash_method == 0) HashInsertOpen(state, state.input_value);
    else HashInsertChain(state, state.input_value);
}

void HashSearch(AppState& state) {
    if (state.hash_method == 0) HashSearchOpen(state, state.input_value);
    else HashSearchChain(state, state.input_value);
}

void HashRemove(AppState& state) {
    if (state.hash_method == 0) HashRemoveOpen(state, state.input_value);
    else HashRemoveChain(state, state.input_value);
}