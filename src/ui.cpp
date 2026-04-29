#include "imgui.h"
#include "ui.h"
#include "hash_algo.h" 
#include "visualizer.h" 
#include "list_algo.h" 
#include "stack_algo.h"
#include "queue_algo.h"
#include "lab17_algo.h"
#include "tree_algo.h"
#include "avl_algo.h"
#include <vector>
#include <algorithm>
#include <sstream>
#include <cmath>

void ApplyTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    // Темний кібер-фон (Глибокий синьо-чорний)
    colors[ImGuiCol_WindowBg]       = ImVec4(0.04f, 0.05f, 0.09f, 1.00f);
    colors[ImGuiCol_ChildBg]        = ImVec4(0.04f, 0.05f, 0.09f, 1.00f);
    colors[ImGuiCol_PopupBg]        = ImVec4(0.04f, 0.05f, 0.09f, 0.96f);

    // Неонові рамки (Бірюзове світіння)
    colors[ImGuiCol_Border]         = ImVec4(0.00f, 1.00f, 0.80f, 0.40f);
    colors[ImGuiCol_BorderShadow]   = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

    // Фони полів вводу
    colors[ImGuiCol_FrameBg]        = ImVec4(0.10f, 0.12f, 0.18f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.15f, 0.20f, 0.30f, 1.00f);
    colors[ImGuiCol_FrameBgActive]  = ImVec4(0.00f, 0.50f, 0.80f, 1.00f);

    // Кнопки
    colors[ImGuiCol_Button]         = ImVec4(0.00f, 0.40f, 0.60f, 1.00f);
    colors[ImGuiCol_ButtonHovered]  = ImVec4(0.00f, 0.60f, 0.80f, 1.00f);
    colors[ImGuiCol_ButtonActive]   = ImVec4(0.00f, 0.80f, 1.00f, 1.00f);

    // Заголовки (Combo box)
    colors[ImGuiCol_Header]         = ImVec4(0.00f, 0.40f, 0.60f, 1.00f);
    colors[ImGuiCol_HeaderHovered]  = ImVec4(0.00f, 0.60f, 0.80f, 1.00f);
    colors[ImGuiCol_HeaderActive]   = ImVec4(0.00f, 0.80f, 1.00f, 1.00f);

    // Текст
    colors[ImGuiCol_Text]           = ImVec4(0.85f, 0.95f, 1.00f, 1.00f);

    style.WindowRounding    = 4.0f;
    style.ChildRounding     = 4.0f;
    style.FrameRounding     = 2.0f;
    style.WindowBorderSize  = 1.0f;
    style.ChildBorderSize   = 1.0f;
    style.FrameBorderSize   = 1.0f;
}

// Хелпер для додавання логів (викличемо з алгоритмів)
void AddLog(AppState& state, const std::string& msg, int type, bool detailed) {
    state.logs.push_back({msg, type, detailed});
}

void RenderUI(AppState& state) {
    static bool last_theme_state = !state.enable_neon_style; 

    if (state.enable_neon_style != last_theme_state) {
        if (state.enable_neon_style) {
            ApplyTheme(); 
        } else {
            ImGui::StyleColorsDark(); 
            ImGuiStyle& style = ImGui::GetStyle();
            style.WindowRounding = 0.0f;
            style.ChildRounding = 0.0f;
            style.FrameRounding = 0.0f;
        }
        last_theme_state = state.enable_neon_style;
    }

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings;
    
    ImGui::Begin("NeoStruct Workspace", nullptr, window_flags);

        // ==========================================
        // 1. ЛІВА ПАНЕЛЬ (Модульне Керування)
        // ==========================================
        ImGui::BeginChild("LeftPanel", ImVec2(320, 0), true);
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.8f, 1.0f), "[ СТРУКТУРА ДАНИХ ]");
        ImGui::Separator();
        ImGui::Spacing();
        
        // Головний перемикач Лабораторних
        const char* modes[] = { 
            "Хеш-таблиці (ЛР 11-12)", 
            "Зв'язні списки (ЛР 13-14)", 
            "Стеки (ЛР 15)", 
            "Черги (ЛР 16)",
            "Пріоритетні черги (ЛР 17)",
            "Двобічні черги - Дек (ЛР 17)",
            "Бінарні дерева пошуку (ЛР 18)",
            "AVL-Дерева (ЛР 19)"
        };
        if (ImGui::Combo("##app_mode", (int*)&state.current_mode, modes, IM_ARRAYSIZE(modes))) {
            AddLog(state, "Змінено режим на: " + std::string(modes[(int)state.current_mode]), 0, false);
            // Тут будемо очищати структури при перемиканні
        }
        
        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

        // Спільний інпут для всіх структур
        ImGui::Text("Значення елемента:");
        if (ImGui::InputInt("##input_val", &state.input_value)) {
            // Якщо користувач почав вводити інше число - знімаємо підсвітку останньої дії
            state.active_hash_index = -1;
        }
        ImGui::Spacing();

        // --- ДИНАМІЧНІ КНОПКИ ЗАЛЕЖНО ВІД РЕЖИМУ ---
        if (state.current_mode == AppMode::HASH_TABLES) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Налаштування Хешування:");
            const char* hash_methods[] = { "Відкрита адресація", "Метод ланцюжків" };
            ImGui::Combo("Метод", &state.hash_method, hash_methods, IM_ARRAYSIZE(hash_methods));
            // Зберігаємо старий розмір, щоб знати, чи треба ресайзити
            int prev_size = state.hash_table_size;

            if (ImGui::InputInt("Розмір таблиці", &state.hash_table_size, 1, 5)) {
                if (state.hash_table_size < 1) state.hash_table_size = 1;
                
                // Якщо розмір реально змінився - перестворюємо таблиці!
                if (state.hash_table_size != prev_size) {
                    ClearHash(state); // Ця функція робить .resize() для всіх векторів
                    AddLog(state, "[System] Розмір таблиці змінено на " + std::to_string(state.hash_table_size), 2);
                }
            }
            
            ImGui::Spacing();
            if (ImGui::Button("Вставити (Insert)", ImVec2(-1, 35))) { HashInsert(state); }
            if (ImGui::Button("Знайти (Search)", ImVec2(-1, 35)))   { HashSearch(state); }
            if (ImGui::Button("Видалити (Remove)", ImVec2(-1, 35))) { HashRemove(state); }
            if (ImGui::Button("Очистити таблицю", ImVec2(-1, 35)))  { ClearHash(state); }
        } 
        else if (state.current_mode == AppMode::LINKED_LISTS) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Операції зі списком:");
            
            const char* list_types[] = { "Однозв'язний (ЛР 13)", "Двозв'язний (ЛР 14)", "Кільцевий (ЛР 14)" };
            if (ImGui::Combo("Тип", &state.list_type, list_types, IM_ARRAYSIZE(list_types))) {
                ListClear(state); // Очищаємо список при зміні типу
                AddLog(state, "[System] Тип списку змінено на: " + std::string(list_types[state.list_type]), 0);
            }
            ImGui::Spacing();

            if (ImGui::Button("Додати в початок (Push Front)", ImVec2(-1, 35))) { ListPushFront(state, state.input_value); }
            if (ImGui::Button("Додати в кінець (Push Back)", ImVec2(-1, 35)))   { ListPushBack(state, state.input_value); }
            if (ImGui::Button("Видалити перший (Pop Front)", ImVec2(-1, 35)))   { ListPopFront(state); }
            if (ImGui::Button("Видалити за значенням", ImVec2(-1, 35)))         { ListRemoveValue(state, state.input_value); }
            if (ImGui::Button("Знайти вузол (Search)", ImVec2(-1, 35)))         { ListSearch(state, state.input_value); }
            if (ImGui::Button("Реверс списку (Reverse)", ImVec2(-1, 35)))       { ListReverse(state); }
            if (ImGui::Button("Очистити список", ImVec2(-1, 35)))               { ListClear(state); }
        }
        else if (state.current_mode == AppMode::STACKS) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Операції зі Стеком (LIFO):");
            if (ImGui::Button("Push (Додати на вершину)", ImVec2(-1, 35)))   { StackPush(state, state.input_value); }
            if (ImGui::Button("Pop (Зняти з вершини)", ImVec2(-1, 35)))      { StackPop(state); }
            if (ImGui::Button("Peek (Переглянути вершину)", ImVec2(-1, 35))) { StackPeek(state); }
            if (ImGui::Button("Очистити Стек", ImVec2(-1, 35)))              { StackClear(state); }
        } else if (state.current_mode == AppMode::QUEUES) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Операції з Чергою (FIFO):");
            if (ImGui::Button("Enqueue (Додати в хвіст)", ImVec2(-1, 35)))    { QueueEnqueue(state, state.input_value); }
            if (ImGui::Button("Dequeue (Видалити з голови)", ImVec2(-1, 35))) { QueueDequeue(state); }
            if (ImGui::Button("Peek (Переглянути голову)", ImVec2(-1, 35)))   { QueuePeek(state); }
            if (ImGui::Button("Очистити Чергу", ImVec2(-1, 35)))              { QueueClear(state); }
        } else if (state.current_mode == AppMode::PRIORITY_QUEUE) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Операції з Пріоритетною чергою:");
            ImGui::InputInt("Пріоритет (більше = важливіше)", &state.input_priority);
            ImGui::Spacing();
            if (ImGui::Button("Enqueue (Додати з пріоритетом)", ImVec2(-1, 35))) { PQueuePush(state, state.input_value, state.input_priority); }
            if (ImGui::Button("Dequeue (Вилучити найвищий)", ImVec2(-1, 35)))    { PQueuePop(state); }
            if (ImGui::Button("Очистити", ImVec2(-1, 35)))                       { Lab17Clear(state); }
        } else if (state.current_mode == AppMode::DEQUE) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Операції з Двобічною чергою (Deque):");
            if (ImGui::Button("Push Front (Додати в початок)", ImVec2(-1, 35)))  { DequePushFront(state, state.input_value); }
            if (ImGui::Button("Push Back (Додати в кінець)", ImVec2(-1, 35)))    { DequePushBack(state, state.input_value); }
            if (ImGui::Button("Pop Front (Видалити з початку)", ImVec2(-1, 35))) { DequePopFront(state); }
            if (ImGui::Button("Pop Back (Видалити з кінця)", ImVec2(-1, 35)))    { DequePopBack(state); }
            if (ImGui::Button("Очистити", ImVec2(-1, 35)))                       { Lab17Clear(state); }
        } else if (state.current_mode == AppMode::BST_TREE || state.current_mode == AppMode::AVL_TREE) {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Операції з Деревом:");
            if (ImGui::Button("Вставити (Insert)", ImVec2(-1, 35))) { 
                if (state.current_mode == AppMode::AVL_TREE) { AVLInsert(state, state.input_value); }
                else { BSTInsert(state, state.input_value); }
            }
            if (ImGui::Button("Знайти (Search)", ImVec2(-1, 35)))   { BSTSearch(state, state.input_value); }
            if (ImGui::Button("Видалити (Delete)", ImVec2(-1, 35))) { 
                if (state.current_mode == AppMode::AVL_TREE) { AVLDelete(state, state.input_value); }
                else { BSTDelete(state, state.input_value); }
            }
            ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Обходи дерева:");
            if (ImGui::Button("Симетричний (InOrder)", ImVec2(-1, 30))) { BSTInOrder(state); }
            if (ImGui::Button("Прямий (PreOrder)", ImVec2(-1, 30)))     { BSTPreOrder(state); }
            if (ImGui::Button("Зворотний (PostOrder)", ImVec2(-1, 30))) { BSTPostOrder(state); }
            ImGui::Spacing();
            if (ImGui::Button("Очистити Дерево", ImVec2(-1, 35)))       { BSTClear(state); }
        }

        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
        /* ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.8f, 1.0f), "[ СИСТЕМА ]");
        ImGui::Checkbox("Неоновий кібер-стиль", &state.enable_neon_style); */
        
        ImGui::EndChild();

        ImGui::SameLine();

        // ==========================================
        // 2. ПРАВА ЗОНА (Полотно + Статистика + Логи)
        // ==========================================
        ImGui::BeginGroup();
            
            // --- ВЕРХНІЙ БЛОК (Полотно) ---
            ImGui::BeginChild("TopRightArea", ImVec2(0, -200), false);
                
                // Даємо 75% під візуалізатор, 25% під статистику/інструкції
                float visualizer_width = ImGui::GetContentRegionAvail().x * 0.75f;
                
                ImGui::BeginChild("VisualizerCanvas", ImVec2(visualizer_width, 0), true, ImGuiWindowFlags_HorizontalScrollbar);
                
                // МАГІЯ ФОНУ (Твоя улюблена!)
                ImDrawList* draw_list = ImGui::GetWindowDrawList();
                ImVec2 v_min = ImGui::GetWindowPos(); 
                ImVec2 v_max = ImVec2(v_min.x + ImGui::GetWindowSize().x, v_min.y + ImGui::GetWindowSize().y);
                
                if (state.enable_neon_style) {
                    float t = (float)ImGui::GetTime(); 
                    // Градієнт
                    draw_list->AddRectFilledMultiColor(v_min, v_max, 
                        IM_COL32(2, 2, 8, 255), IM_COL32(12, 2, 12, 255), 
                        IM_COL32(0, 12, 25, 255), IM_COL32(0, 25 + sin(t*0.5f)*12, 38, 255));

                    // Паралакс-сітка
                    float grid_sz = 60.0f;
                    float speed = 30.0f;
                    float offset_y = fmodf(t * speed, grid_sz);
                    for (float y = v_min.y + offset_y; y < v_max.y; y += grid_sz) {
                        float alpha = (y - v_min.y) / (v_max.y - v_min.y); 
                        draw_list->AddLine(ImVec2(v_min.x, y), ImVec2(v_max.x, y), ImGui::GetColorU32(ImVec4(0.0f, 0.8f, 1.0f, 0.02f + alpha * 0.1f)), 1.0f);
                    }
                    for (float x = v_min.x; x < v_max.x; x += grid_sz) {
                        float dist = std::abs((x - v_min.x) - (v_max.x - v_min.x)/2.0f) / ((v_max.x - v_min.x)/2.0f);
                        draw_list->AddLine(ImVec2(x, v_min.y), ImVec2(x, v_max.y), ImGui::GetColorU32(ImVec4(0.0f, 0.8f, 1.0f, std::max(0.0f, 0.15f - dist * 0.15f))), 1.0f);
                    }

                    // Лазерний сканер
                    float scanline_h = 120.0f; 
                    float scanline_y = v_min.y + fmodf(t * 150.0f, (v_max.y - v_min.y) + scanline_h) - scanline_h;
                    if (scanline_y > v_min.y - scanline_h && scanline_y < v_max.y) {
                        draw_list->AddLine(ImVec2(v_min.x, scanline_y + scanline_h/2), ImVec2(v_max.x, scanline_y + scanline_h/2), ImGui::GetColorU32(ImVec4(0.0f, 1.0f, 0.8f, 0.5f)), 1.5f);
                    }
                } else {
                    draw_list->AddRectFilled(v_min, v_max, IM_COL32(15, 15, 20, 255));
                }

                RenderDataStructure(state);

                ImGui::EndChild();

                ImGui::SameLine();

                // Панель статистики (Праворуч)
                ImGui::BeginChild("StatsArea", ImVec2(0, 0), true);
                ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.8f, 1.0f), "[ СТАТИСТИКА ]");
                ImGui::Separator(); ImGui::Spacing();
                
                if (state.current_mode == AppMode::HASH_TABLES) {
                    ImGui::Text("Колізій: %d", state.hash_collision_count);
                    // Додамо Load Factor та інше пізніше
                }
                if (state.current_mode == AppMode::HASH_TABLES) {
                    ImGui::Text("Колізій: %d", state.hash_collision_count);
                } else if (state.current_mode == AppMode::LINKED_LISTS) {
                    ImGui::Text("Кількість вузлів: %d", (int)state.linked_list.size());
                    if (state.linked_list.empty()) {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.5f, 1.0f), "Статус: Порожній");
                    } else {
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Голова: %d", state.linked_list.front());
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Хвіст: %d", state.linked_list.back());
                    }
                } else if (state.current_mode == AppMode::STACKS) {
                    ImGui::Text("Кількість елементів: %d", (int)state.stack_data.size());
                    if (state.stack_data.empty()) {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.5f, 1.0f), "Статус: Порожній (Underflow)");
                    } else {
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Вершина (Top): %d", state.stack_data.back());
                        
                        // ДОДАТКОВЕ ЗАВДАННЯ НА ВИСОКИЙ БАЛ
                        long long sum = 0;
                        for (int v : state.stack_data) sum += v;
                        double avg = (double)sum / state.stack_data.size();
                        
                        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
                        ImGui::TextColored(ImVec4(0.0f, 0.8f, 1.0f, 1.0f), "Сума елементів: %lld", sum);
                        ImGui::TextColored(ImVec4(0.0f, 0.8f, 1.0f, 1.0f), "Середнє значення: %.2f", avg);
                    }
                } else if (state.current_mode == AppMode::QUEUES) {
                    ImGui::Text("Кількість елементів: %d", (int)state.queue_data.size());
                    if (state.queue_data.empty()) {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.5f, 1.0f), "Статус: Порожня");
                    } else {
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Голова (Front): %d", state.queue_data.front());
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Хвіст (Rear): %d", state.queue_data.back());
                        
                        // ДОДАТКОВЕ ЗАВДАННЯ НА ВИСОКИЙ БАЛ
                        int min_val = state.queue_data[0];
                        int max_val = state.queue_data[0];
                        for (int v : state.queue_data) {
                            if (v < min_val) min_val = v;
                            if (v > max_val) max_val = v;
                        }
                        
                        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
                        ImGui::TextColored(ImVec4(0.0f, 0.8f, 1.0f, 1.0f), "Мінімальний елемент: %d", min_val);
                        ImGui::TextColored(ImVec4(0.0f, 0.8f, 1.0f, 1.0f), "Максимальний елемент: %d", max_val);
                    }
                } else if (state.current_mode == AppMode::PRIORITY_QUEUE) {
                    ImGui::Text("Кількість елементів: %d", (int)state.pqueue_data.size());
                    if (state.pqueue_data.empty()) {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.5f, 1.0f), "Статус: Порожня");
                    } else {
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Найвищий пріоритет: %d", state.pqueue_data.front().priority);
                        ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), "Значення на вихід: %d", state.pqueue_data.front().value);
                    }
                } else if (state.current_mode == AppMode::DEQUE) {
                    ImGui::Text("Кількість елементів: %d", (int)state.deque_data.size());
                    if (state.deque_data.empty()) {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.5f, 1.0f), "Статус: Порожній");
                    } else {
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Голова (Front): %d", state.deque_data.front());
                        ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.2f, 1.0f), "Хвіст (Back): %d", state.deque_data.back());
                    }
                } else if (state.current_mode == AppMode::BST_TREE || state.current_mode == AppMode::AVL_TREE) {
                    ImGui::Text("Кількість вузлів: %d", state.tree_node_count);
                    if (state.bst_root == nullptr) {
                        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.5f, 1.0f), "Статус: Порожнє");
                    } else {
                        ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Корінь (Root): %d", state.bst_root->data);
                    }
                    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
                    ImGui::TextColored(ImVec4(0.0f, 0.8f, 1.0f, 1.0f), "Останній обхід:");
                    ImGui::TextWrapped("%s", state.traversal_result.empty() ? "Ще не виконувався" : state.traversal_result.c_str());
                }  else {
                    ImGui::Text("Кількість елементів: 0");
                }
                
                ImGui::EndChild();

            ImGui::EndChild(); // Кінець верхнього блоку

            // --- НИЖНІЙ БЛОК (Логи) ---
            ImGui::BeginChild("LogArea", ImVec2(0, 0), true);
            
            ImGui::Checkbox("Показувати детальні кроки (Detailed Logs)", &state.show_detailed_logs);
            ImGui::Separator();
            
            ImGui::BeginChild("LogScroll", ImVec2(0, 0), false, ImGuiWindowFlags_AlwaysVerticalScrollbar);
            
            // Розумний вивід логів
            for (const auto& log : state.logs) {
                if (log.is_detailed && !state.show_detailed_logs) continue;

                ImVec4 color;
                switch (log.type) {
                    case 0: color = ImVec4(0.4f, 0.8f, 1.0f, 1.0f); break; // Info (Синій)
                    case 1: color = ImVec4(0.2f, 1.0f, 0.4f, 1.0f); break; // Success (Зелений)
                    case 2: color = ImVec4(1.0f, 0.8f, 0.2f, 1.0f); break; // Warning (Жовтий)
                    case 3: color = ImVec4(1.0f, 0.3f, 0.3f, 1.0f); break; // Error (Червоний)
                    default: color = ImVec4(0.8f, 0.8f, 0.8f, 1.0f); break;
                }
                
                ImGui::TextColored(color, "> %s", log.message.c_str());
            }
            
            // Авто-скрол донизу
            if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
                ImGui::SetScrollHereY(1.0f);
            }
            
            ImGui::EndChild();
            ImGui::EndChild();

        ImGui::EndGroup();
    ImGui::End();
}