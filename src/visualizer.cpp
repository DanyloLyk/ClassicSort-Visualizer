#include <cmath>
#include <algorithm>
#include <sstream>
#include <iomanip>

#include "imgui.h"
#include "visualizer.h"
#include "static.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- КОНВЕРТАЦІЯ СИСТЕМ ЧИСЛЕННЯ (Зі старого проєкту) ---
std::string FormatNum(int val, int sys) {
    std::stringstream ss;
    if (sys == 0) { ss << val; } 
    else if (sys == 1) { 
        ss << std::hex << std::uppercase << std::abs(val); 
        if (val < 0) return "-" + ss.str();
    } 
    else if (sys == 2) {
        if (val == 0) return "0";
        std::string b = "";
        int v = std::abs(val);
        while(v > 0) { b = (v % 2 == 0 ? "0" : "1") + b; v /= 2; }
        return (val < 0 ? "-" : "") + b;
    } 
    else if (sys == 3) { 
        ss << "0" << std::oct << std::abs(val); 
        if (val < 0) return "-" + ss.str();
    }
    return ss.str();
}

// =========================================================================
// УНІВЕРСАЛЬНИЙ МАЛЮВАЛЬНИК ВУЗЛІВ (NODES) ЗІ СТРІЛОЧКАМИ
// =========================================================================
void DrawNode(ImDrawList* draw_list, ImVec2 center, float size, const std::string& text, 
              ImU32 box_col, ImU32 border_col, ImU32 text_col, float border_thickness, 
              bool arrow_right, bool arrow_down) {
    
    ImVec2 p_min(center.x - size / 2.0f, center.y - size / 2.0f);
    ImVec2 p_max(center.x + size / 2.0f, center.y + size / 2.0f);

    // Малюємо сам блок
    draw_list->AddRectFilled(p_min, p_max, box_col, 8.0f);
    draw_list->AddRect(p_min, p_max, border_col, 8.0f, 0, border_thickness);

    // Текст по центру
    if (!text.empty()) {
        ImFont* font = ImGui::GetFont();
        float font_size = std::clamp(size * 0.45f, 12.0f, 24.0f);
        ImVec2 text_size = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, text.c_str());
        ImVec2 text_pos(center.x - text_size.x * 0.5f, center.y - text_size.y * 0.5f);
        draw_list->AddText(font, font_size, text_pos, text_col, text.c_str());
    }

    // Стрілочка вправо (для ланцюжків і списків)
    if (arrow_right) {
        float arrow_len = 25.0f;
        ImVec2 start(p_max.x, center.y);
        ImVec2 end(p_max.x + arrow_len, center.y);
        draw_list->AddLine(start, end, border_col, 2.5f);
        draw_list->AddTriangleFilled(
            ImVec2(end.x, end.y), 
            ImVec2(end.x - 6.0f, end.y - 4.0f), 
            ImVec2(end.x - 6.0f, end.y + 4.0f), 
            border_col);
    }
}

// =========================================================================
// ВІЗУАЛІЗАТОР ХЕШ-ТАБЛИЦЬ (Лаби 11-12)
// =========================================================================
void RenderHashTable(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size) {
    float slot_size = 55.0f;
    float slot_spacing = 20.0f;
    float fn_vertical = slot_size + slot_spacing;
    float base_x = canvas_pos.x + 50.0f;
    float base_y = canvas_pos.y + 40.0f;
    float required_width = 0.0f;
    float required_height = 0.0f;
    float time = (float)ImGui::GetTime();

    // Визначаємо статус останньої дії з логів
    int last_log_type = state.logs.empty() ? 0 : state.logs.back().type;

    // 1. ВІДКРИТА АДРЕСАЦІЯ
    if (state.hash_method == 0) {
        int max_rows = std::max(1, int((canvas_size.y - 80.0f) / fn_vertical));
        float local_x = base_x;
        float local_y = base_y;
        int col = 0;

        for (int i = 0; i < state.hash_table_size; i++) {
            if (i > 0 && (i % max_rows) == 0) { col++; local_y = base_y; }
            local_x = base_x + col * (slot_size + 60.0f);
            float y = local_y; local_y += fn_vertical;

            bool used = state.hash_open_used[i];
            bool active = (i == state.active_hash_index);
            bool matches_input = (used && state.hash_open_table[i] == state.input_value);
            
            // Плавна нескінченна пульсація (зробили амплітуду і швидкість набагато більшою!)
            float pulse = active ? (1.0f + 0.4f * sin(time * 8.0f)) : 1.0f;

            // Дефолтні кольори
            ImU32 boxCol = used ? IM_COL32(22, 85, 130, 220) : IM_COL32(30, 40, 60, 100);
            ImU32 borderCol = IM_COL32(100, 200, 255, used ? 180 : 80);
            float borderThickness = 1.5f;

            // Якщо клітинка активна після дії (БЕЗ ТАЙМЕРА)
            if (active) {
                borderThickness = 4.0f * pulse; // Товста пульсуюча рамка
                if (last_log_type == 1) { // УСПІХ (Зелений)
                    borderCol = IM_COL32(50, 255, 100, 255);
                    if (used) boxCol = IM_COL32(30, 150, 60, 220);
                } else if (last_log_type == 3) { // ПОМИЛКА (Червоний)
                    borderCol = IM_COL32(255, 50, 50, 255);
                    boxCol = IM_COL32(180, 40, 40, 220);
                } else { // ІНШЕ (Помаранчевий)
                    borderCol = IM_COL32(255, 150, 50, 255);
                    if (used) boxCol = IM_COL32(150, 80, 30, 220);
                }
            } 
            // Живий пошук (Жовта рамка)
            else if (matches_input) {
                borderCol = IM_COL32(255, 215, 90, 220);
                borderThickness = 2.5f;
            }

            std::string idx_str = "[" + std::to_string(i) + "]";
            draw_list->AddText(ImGui::GetFont(), 15.0f, ImVec2(local_x - 35.0f, y + slot_size * 0.5f - 8.0f), IM_COL32(150, 180, 220, 255), idx_str.c_str());
            std::string text = used ? FormatNum(state.hash_open_table[i], 0) : "";
            DrawNode(draw_list, ImVec2(local_x, y + slot_size * 0.5f), slot_size, text, boxCol, borderCol, IM_COL32(255, 255, 255, 255), borderThickness);

            required_width = std::max(required_width, local_x + slot_size - canvas_pos.x);
            required_height = std::max(required_height, y + slot_size - canvas_pos.y);
        }
    } 
    // 2. МЕТОД ЛАНЦЮЖКІВ
    else {
        float max_x = base_x;
        for (int i = 0; i < state.hash_table_size; i++) {
            float y = base_y + i * fn_vertical;
            float x = base_x;
            bool active = (i == state.active_hash_index);
            
            // Потужна пульсація
            float pulse = active ? (1.0f + 0.4f * sin(time * 8.0f)) : 1.0f;

            // Базовий слот (голова ланцюжка)
            ImU32 baseBox = IM_COL32(20, 40, 60, 150);
            ImU32 baseBorder = IM_COL32(100, 200, 255, 100);
            float baseBorderThickness = 1.5f;

            if (active) { 
                baseBorderThickness = 4.0f * pulse;
                if (last_log_type == 3) { // Помилка - база червона
                    baseBorder = IM_COL32(255, 50, 50, 255);
                    baseBox = IM_COL32(180, 40, 40, 220);
                } else if (last_log_type == 1) { // Успіх - база зелена
                    baseBorder = IM_COL32(50, 255, 100, 255);
                } else { // Помаранчева
                    baseBorder = IM_COL32(255, 150, 50, 255);
                }
            }

            draw_list->AddText(ImGui::GetFont(), 15.0f, ImVec2(x - 35.0f, y + slot_size*0.5f - 8.0f), IM_COL32(150, 180, 220, 255), ("[" + std::to_string(i) + "]").c_str());
            bool has_elements = !state.hash_chain_table[i].empty();
            DrawNode(draw_list, ImVec2(x, y + slot_size*0.5f), slot_size, "", baseBox, baseBorder, IM_COL32(255, 255, 255, 255), baseBorderThickness, has_elements);

            // Сам ланцюжок
            float chain_x = x + slot_size + 15.0f; 
            for (size_t j = 0; j < state.hash_chain_table[i].size(); j++) {
                float node_x = chain_x + j * (slot_size + 30.0f);
                
                ImU32 nodeBox = IM_COL32(34, 100, 170, 255);
                ImU32 nodeBorder = IM_COL32(100, 210, 255, 255);
                float nodeBorderThickness = 2.0f;
                bool matches_input = (state.hash_chain_table[i][j] == state.input_value);

                // Якщо це шуканий/вставлений елемент
                if (active && matches_input) {
                    nodeBorderThickness = 4.0f * pulse;
                    if (last_log_type == 1) { // Успіх (Зелений)
                        nodeBorder = IM_COL32(50, 255, 100, 255);
                        nodeBox = IM_COL32(30, 150, 60, 220);
                    } else if (last_log_type != 3) { // Вставка (Помаранчевий)
                        nodeBorder = IM_COL32(255, 150, 50, 255);
                        nodeBox = IM_COL32(150, 80, 30, 220);
                    }
                } 
                // Живий пошук (Жовтий)
                else if (matches_input) {
                    nodeBorder = IM_COL32(255, 215, 90, 220);
                    nodeBorderThickness = 2.5f;
                }

                bool has_next = (j < state.hash_chain_table[i].size() - 1);
                DrawNode(draw_list, ImVec2(node_x, y + slot_size*0.5f), slot_size, FormatNum(state.hash_chain_table[i][j], 0), nodeBox, nodeBorder, IM_COL32(255, 255, 255, 255), nodeBorderThickness, has_next);
                
                max_x = std::max(max_x, node_x + slot_size);
            }

            required_height = std::max(required_height, y + slot_size - canvas_pos.y);
        }
        required_width = std::max(required_width, max_x - canvas_pos.x);
    }

    ImGui::Dummy(ImVec2(required_width + 100.0f, required_height + 100.0f));
}

// =========================================================================
// ВІЗУАЛІЗАТОР ОДНОЗВ'ЯЗНОГО СПИСКУ (Лаба 13)
// =========================================================================
void RenderLinkedLists(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size) {
    float slot_size = 60.0f;
    float spacing = 55.0f; // Збільшений відступ для подвійних стрілок
    float start_x = canvas_pos.x + 120.0f; 
    float start_y = canvas_pos.y + canvas_size.y / 2.0f;
    float time = (float)ImGui::GetTime();

    if (state.linked_list.empty()) {
        ImGui::SetCursorScreenPos(ImVec2(canvas_pos.x + 50.0f, start_y - 20.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Список порожній (HEAD == nullptr)");
        return;
    }

    // Напис HEAD
    draw_list->AddText(ImGui::GetFont(), 18.0f, ImVec2(start_x - 20.0f, start_y - slot_size - 40.0f), IM_COL32(50, 255, 150, 255), "HEAD");
    draw_list->AddLine(ImVec2(start_x, start_y - slot_size - 15.0f), ImVec2(start_x, start_y - slot_size/2 - 5.0f), IM_COL32(50, 255, 150, 255), 3.0f);
    draw_list->AddTriangleFilled(ImVec2(start_x, start_y - slot_size/2 - 2.0f), ImVec2(start_x - 5.0f, start_y - slot_size/2 - 10.0f), ImVec2(start_x + 5.0f, start_y - slot_size/2 - 10.0f), IM_COL32(50, 255, 150, 255));

    // Якщо це двозв'язний список, малюємо NULL зліва (prev першого вузла)
    if (state.list_type == 1) {
        draw_list->AddText(ImGui::GetFont(), 18.0f, ImVec2(start_x - slot_size - 45.0f, start_y - 10.0f), IM_COL32(255, 100, 100, 255), "NULL");
        draw_list->AddLine(ImVec2(start_x - slot_size/2, start_y + 10.0f), ImVec2(start_x - slot_size - 5.0f, start_y + 10.0f), IM_COL32(100, 210, 255, 255), 2.5f);
        draw_list->AddTriangleFilled(ImVec2(start_x - slot_size - 5.0f, start_y + 10.0f), ImVec2(start_x - slot_size + 1.0f, start_y + 6.0f), ImVec2(start_x - slot_size + 1.0f, start_y + 14.0f), IM_COL32(100, 210, 255, 255));
    }

    int last_log_type = state.logs.empty() ? 0 : state.logs.back().type;
    float current_x = start_x;

    for (size_t i = 0; i < state.linked_list.size(); i++) {
        bool active = (i == state.active_list_index);
        bool matches_input = (state.linked_list[i] == state.input_value);
        float pulse = active ? (1.0f + 0.4f * sin(time * 8.0f)) : 1.0f;
        
        ImU32 boxCol = IM_COL32(34, 100, 170, 220);
        ImU32 borderCol = IM_COL32(100, 210, 255, 255);
        float borderThickness = 2.0f;

        if (active) {
            borderThickness = 4.0f * pulse;
            if (last_log_type == 1) { borderCol = IM_COL32(50, 255, 100, 255); boxCol = IM_COL32(30, 150, 60, 220); }
            else { borderCol = IM_COL32(255, 150, 50, 255); boxCol = IM_COL32(150, 80, 30, 220); }
        } else if (matches_input) {
            borderCol = IM_COL32(255, 215, 90, 220);
            borderThickness = 3.0f;
        }

        // Викликаємо DrawNode БЕЗ стандартної стрілки (false в кінці)
        DrawNode(draw_list, ImVec2(current_x, start_y), slot_size, std::to_string(state.linked_list[i]), boxCol, borderCol, IM_COL32(255, 255, 255, 255), borderThickness, false);
        
        // --- МАЛЮЄМО КАСТОМНІ СТРІЛКИ МІЖ ВУЗЛАМИ ---
        bool has_next = (i < state.linked_list.size() - 1);
        if (has_next) {
            float right_edge = current_x + slot_size / 2.0f;
            float left_edge = current_x + slot_size / 2.0f + spacing; 
            
            if (state.list_type == 1) { // Двозв'язний (Дві стрілки: туди й назад)
                // Вправо (next)
                draw_list->AddLine(ImVec2(right_edge, start_y - 10.0f), ImVec2(left_edge, start_y - 10.0f), IM_COL32(100, 210, 255, 255), 2.5f);
                draw_list->AddTriangleFilled(ImVec2(left_edge, start_y - 10.0f), ImVec2(left_edge - 6.0f, start_y - 14.0f), ImVec2(left_edge - 6.0f, start_y - 6.0f), IM_COL32(100, 210, 255, 255));
                // Вліво (prev)
                draw_list->AddLine(ImVec2(left_edge, start_y + 10.0f), ImVec2(right_edge, start_y + 10.0f), IM_COL32(100, 210, 255, 255), 2.5f);
                draw_list->AddTriangleFilled(ImVec2(right_edge, start_y + 10.0f), ImVec2(right_edge + 6.0f, start_y + 6.0f), ImVec2(right_edge + 6.0f, start_y + 14.0f), IM_COL32(100, 210, 255, 255));
            } else { // Однозв'язний / Кільцевий (Одна стрілка)
                draw_list->AddLine(ImVec2(right_edge, start_y), ImVec2(left_edge, start_y), IM_COL32(100, 210, 255, 255), 2.5f);
                draw_list->AddTriangleFilled(ImVec2(left_edge, start_y), ImVec2(left_edge - 6.0f, start_y - 4.0f), ImVec2(left_edge - 6.0f, start_y + 4.0f), IM_COL32(100, 210, 255, 255));
            }
        }

        draw_list->AddText(ImGui::GetFont(), 14.0f, ImVec2(current_x - 12.0f, start_y + slot_size/2 + 10.0f), IM_COL32(150, 180, 220, 255), ("Node " + std::to_string(i)).c_str());
        current_x += slot_size + spacing;
    }
    
    // --- КІНЦІВКА СПИСКУ ---
    if (state.list_type == 2) { // Кільцевий - довга стрілка назад
        float first_x = start_x;
        float last_x = current_x - slot_size - spacing;
        float bottom_y = start_y + slot_size / 2.0f + 30.0f;
        
        draw_list->AddLine(ImVec2(last_x, start_y + slot_size / 2.0f), ImVec2(last_x, bottom_y), IM_COL32(255, 100, 200, 255), 2.5f);
        draw_list->AddLine(ImVec2(last_x, bottom_y), ImVec2(first_x, bottom_y), IM_COL32(255, 100, 200, 255), 2.5f);
        draw_list->AddLine(ImVec2(first_x, bottom_y), ImVec2(first_x, start_y + slot_size / 2.0f + 5.0f), IM_COL32(255, 100, 200, 255), 2.5f);
        draw_list->AddTriangleFilled(ImVec2(first_x, start_y + slot_size / 2.0f + 5.0f), ImVec2(first_x - 5.0f, start_y + slot_size / 2.0f + 11.0f), ImVec2(first_x + 5.0f, start_y + slot_size / 2.0f + 11.0f), IM_COL32(255, 100, 200, 255));
        draw_list->AddText(ImGui::GetFont(), 14.0f, ImVec2((first_x + last_x)/2 - 40.0f, bottom_y + 5.0f), IM_COL32(255, 100, 200, 255), "tail->next = head");
    } else { // Однозв'язний та Двозв'язний - просто малюємо NULL справа
        draw_list->AddText(ImGui::GetFont(), 20.0f, ImVec2(current_x - spacing + slot_size/2.0f + 15.0f, start_y - 12.0f), IM_COL32(255, 100, 100, 255), "NULL");
    }

    ImGui::Dummy(ImVec2(current_x - canvas_pos.x + 80.0f, canvas_size.y));
}

void RenderStacks(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size) {
    float slot_width = 120.0f;
    float slot_height = 45.0f;
    float spacing = 10.0f;
    
    // МАГІЯ ДЛЯ СКРОЛУ: Рахуємо необхідну висоту
    float required_height = (state.stack_data.size() + 2) * (slot_height + spacing) + 100.0f;
    float total_h = std::max(canvas_size.y, required_height);

    float start_x = canvas_pos.x + canvas_size.x / 2.0f;
    // Дно стакана тепер залежить від total_h
    float start_y = canvas_pos.y + total_h - 60.0f; 
    float time = (float)ImGui::GetTime();

    // Малюємо неоновий "стакан"
    float glass_h = std::max(300.0f, (slot_height + spacing) * (state.stack_data.size() + 1)); 
    draw_list->AddLine(ImVec2(start_x - slot_width/2 - 15, start_y - glass_h), ImVec2(start_x - slot_width/2 - 15, start_y + 15), IM_COL32(100, 210, 255, 100), 4.0f);
    draw_list->AddLine(ImVec2(start_x + slot_width/2 + 15, start_y - glass_h), ImVec2(start_x + slot_width/2 + 15, start_y + 15), IM_COL32(100, 210, 255, 100), 4.0f);
    draw_list->AddLine(ImVec2(start_x - slot_width/2 - 17, start_y + 15), ImVec2(start_x + slot_width/2 + 17, start_y + 15), IM_COL32(100, 210, 255, 100), 4.0f);

    if (state.stack_data.empty()) {
        ImGui::SetCursorScreenPos(ImVec2(start_x - 60.0f, start_y - 20.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Стек порожній");
    } else {
        int last_log_type = state.logs.empty() ? 0 : state.logs.back().type;

        for (size_t i = 0; i < state.stack_data.size(); i++) {
            float y = start_y - i * (slot_height + spacing) - slot_height/2;
            
            bool is_top = (i == state.stack_data.size() - 1);
            float pulse = is_top ? (1.0f + 0.3f * sin(time * 8.0f)) : 1.0f;
            
            ImU32 boxCol = IM_COL32(34, 100, 170, 220);
            ImU32 borderCol = IM_COL32(100, 210, 255, 255);
            float borderThickness = 2.0f;

            if (is_top && (time - state.last_action_time < 1.0f)) {
                borderThickness = 4.0f * pulse;
                if (last_log_type == 1) { borderCol = IM_COL32(50, 255, 100, 255); boxCol = IM_COL32(30, 150, 60, 220); }
                else if (last_log_type == 3) { borderCol = IM_COL32(255, 50, 50, 255); boxCol = IM_COL32(180, 40, 40, 220); }
            }

            ImVec2 p_min(start_x - slot_width/2.0f, y - slot_height/2.0f);
            ImVec2 p_max(start_x + slot_width/2.0f, y + slot_height/2.0f);
            draw_list->AddRectFilled(p_min, p_max, boxCol, 6.0f);
            draw_list->AddRect(p_min, p_max, borderCol, 6.0f, 0, borderThickness);
            
            std::string text = std::to_string(state.stack_data[i]);
            ImVec2 text_size = ImGui::GetFont()->CalcTextSizeA(18.0f, FLT_MAX, 0.0f, text.c_str());
            draw_list->AddText(ImGui::GetFont(), 18.0f, ImVec2(start_x - text_size.x/2.0f, y - text_size.y/2.0f), IM_COL32(255, 255, 255, 255), text.c_str());

            if (is_top) {
                draw_list->AddText(ImGui::GetFont(), 16.0f, ImVec2(start_x + slot_width/2 + 30.0f, y - 8.0f), IM_COL32(50, 255, 150, 255), "<- TOP");
            }
        }
    }
    
    // Змушуємо з'явитися вертикальний скролбар
    ImGui::Dummy(ImVec2(canvas_size.x, total_h));
}

void RenderQueues(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size) {
    float slot_width = 80.0f;
    float slot_height = 80.0f;
    float spacing = 20.0f;
    
    // Рахуємо ширину для горизонтального скролу
    float required_width = (state.queue_data.size() + 2) * (slot_width + spacing) + 150.0f;
    float total_w = std::max(canvas_size.x, required_width);

    float start_x = canvas_pos.x + 100.0f;
    float start_y = canvas_pos.y + canvas_size.y / 2.0f; 
    float time = (float)ImGui::GetTime();

    // Малюємо "тунель" черги (дві горизонтальні лінії)
    float tunnel_w = std::max(400.0f, (slot_width + spacing) * (state.queue_data.size() + 1));
    draw_list->AddLine(ImVec2(start_x - 50, start_y - slot_height/2 - 15), ImVec2(start_x + tunnel_w, start_y - slot_height/2 - 15), IM_COL32(100, 210, 255, 100), 4.0f);
    draw_list->AddLine(ImVec2(start_x - 50, start_y + slot_height/2 + 15), ImVec2(start_x + tunnel_w, start_y + slot_height/2 + 15), IM_COL32(100, 210, 255, 100), 4.0f);

    if (state.queue_data.empty()) {
        ImGui::SetCursorScreenPos(ImVec2(start_x, start_y - 10.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Черга порожня");
    } else {
        int last_log_type = state.logs.empty() ? 0 : state.logs.back().type;
        std::string last_msg = state.logs.empty() ? "" : state.logs.back().message;
        
        // Читаємо лог, щоб зрозуміти, з якого боку була дія
        bool action_is_enqueue = (last_msg.find("Enqueue") != std::string::npos);
        bool action_is_front_op = (last_msg.find("Dequeue") != std::string::npos || last_msg.find("Peek") != std::string::npos);

        for (size_t i = 0; i < state.queue_data.size(); i++) {
            float x = start_x + i * (slot_width + spacing) + slot_width/2;
            
            bool is_front = (i == 0);
            bool is_rear = (i == state.queue_data.size() - 1);
            
            // Визначаємо, чи треба підсвічувати САМЕ ЦЕЙ блок зараз
            bool highlight_this = false;
            if (time - state.last_action_time < 1.0f) {
                if (is_front && action_is_front_op) highlight_this = true;
                if (is_rear && action_is_enqueue) highlight_this = true;
            }

            float pulse = highlight_this ? (1.0f + 0.4f * sin(time * 8.0f)) : 1.0f;
            
            ImU32 boxCol = IM_COL32(34, 100, 170, 220);
            ImU32 borderCol = IM_COL32(100, 210, 255, 255);
            float borderThickness = 2.0f;

            if (highlight_this) {
                borderThickness = 4.0f * pulse;
                if (last_log_type == 1) { // Успіх (Зелений)
                    borderCol = IM_COL32(50, 255, 100, 255); 
                    boxCol = IM_COL32(30, 150, 60, 220); 
                } else if (last_log_type == 3) { // Помилка (Червоний)
                    borderCol = IM_COL32(255, 50, 50, 255); 
                    boxCol = IM_COL32(180, 40, 40, 220); 
                } else { // Peek (Жовтий)
                    borderCol = IM_COL32(255, 215, 90, 255); 
                }
            }

            DrawNode(draw_list, ImVec2(x, start_y), slot_width, std::to_string(state.queue_data[i]), boxCol, borderCol, IM_COL32(255, 255, 255, 255), borderThickness, false);

            if (is_front) {
                draw_list->AddText(ImGui::GetFont(), 16.0f, ImVec2(x - 20.0f, start_y + slot_height/2 + 25.0f), IM_COL32(50, 255, 150, 255), "FRONT");
            }
            if (is_rear) {
                draw_list->AddText(ImGui::GetFont(), 16.0f, ImVec2(x - 20.0f, start_y - slot_height/2 - 40.0f), IM_COL32(255, 150, 50, 255), "REAR");
            }
        }
    }
    
    // Змушуємо з'явитися горизонтальний скролбар
    ImGui::Dummy(ImVec2(total_w, canvas_size.y));
}

// =========================================================================
// ВІЗУАЛІЗАТОР ПРІОРИТЕТНОЇ ЧЕРГИ (Лаба 17)
// =========================================================================
void RenderPQueue(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size) {
    float slot_width = 80.0f; float spacing = 30.0f;
    float start_x = canvas_pos.x + 100.0f;
    float start_y = canvas_pos.y + canvas_size.y / 2.0f;
    float time = (float)ImGui::GetTime();

    if (state.pqueue_data.empty()) {
        ImGui::SetCursorScreenPos(ImVec2(start_x, start_y - 10.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Пріоритетна черга порожня");
        return;
    }

    float total_w = (state.pqueue_data.size() + 2) * (slot_width + spacing) + 150.0f;

    for (size_t i = 0; i < state.pqueue_data.size(); i++) {
        float x = start_x + i * (slot_width + spacing) + slot_width/2;
        bool active = (i == state.active_list_index);
        float pulse = active ? (1.0f + 0.4f * sin(time * 8.0f)) : 1.0f;

        ImU32 boxCol = IM_COL32(34, 100, 170, 220);
        ImU32 borderCol = IM_COL32(100, 210, 255, 255);
        float borderThickness = 2.0f;

        if (active && (time - state.last_action_time < 1.0f)) {
            borderThickness = 4.0f * pulse;
            borderCol = IM_COL32(50, 255, 100, 255); // Зелений спалах
        }

        // Малюємо стрілочку до наступного елемента (крім останнього)
        bool has_next = (i < state.pqueue_data.size() - 1);
        
        // Малюємо основний вузол
        DrawNode(draw_list, ImVec2(x, start_y), slot_width, std::to_string(state.pqueue_data[i].value), boxCol, borderCol, IM_COL32(255, 255, 255, 255), borderThickness, has_next);

        // --- МАЛЮЄМО БЕДЖ ПРІОРИТЕТУ ---
        ImVec2 badge_min(x - 22.0f, start_y - 40.0f - 25.0f);
        ImVec2 badge_max(x + 22.0f, start_y - 40.0f - 5.0f);
        draw_list->AddRectFilled(badge_min, badge_max, IM_COL32(255, 140, 0, 255), 4.0f); // Помаранчевий бедж
        draw_list->AddRect(badge_min, badge_max, IM_COL32(255, 200, 100, 255), 4.0f, 0, 1.5f);
        
        std::string pr_str = "P: " + std::to_string(state.pqueue_data[i].priority);
        ImVec2 txt_sz = ImGui::GetFont()->CalcTextSizeA(14.0f, FLT_MAX, 0.0f, pr_str.c_str());
        draw_list->AddText(ImGui::GetFont(), 14.0f, ImVec2(x - txt_sz.x/2, start_y - 40.0f - 15.0f - txt_sz.y/2), IM_COL32(255, 255, 255, 255), pr_str.c_str());
    }
    ImGui::Dummy(ImVec2(total_w, canvas_size.y));
}

// =========================================================================
// ВІЗУАЛІЗАТОР ДЕКА (Лаба 17)
// =========================================================================
void RenderDeque(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size) {
    float slot_width = 80.0f; float spacing = 20.0f;
    float start_x = canvas_pos.x + 150.0f;
    float start_y = canvas_pos.y + canvas_size.y / 2.0f;
    float time = (float)ImGui::GetTime();

    float tunnel_w = std::max(400.0f, (slot_width + spacing) * (state.deque_data.size() + 1));
    // Фіолетовий кібер-тунель
    draw_list->AddLine(ImVec2(start_x - 70, start_y - 55.0f), ImVec2(start_x + tunnel_w, start_y - 55.0f), IM_COL32(200, 100, 255, 150), 4.0f);
    draw_list->AddLine(ImVec2(start_x - 70, start_y + 55.0f), ImVec2(start_x + tunnel_w, start_y + 55.0f), IM_COL32(200, 100, 255, 150), 4.0f);

    if (state.deque_data.empty()) {
        ImGui::SetCursorScreenPos(ImVec2(start_x, start_y - 10.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Дек порожній");
        return;
    }

    // Читаємо лог, щоб знати, з якого боку була дія
    std::string last_msg = state.logs.empty() ? "" : state.logs.back().message;
    bool is_front_op = (last_msg.find("ПОЧАТ") != std::string::npos);
    bool is_back_op = (last_msg.find("КІНЕЦ") != std::string::npos);

    for (size_t i = 0; i < state.deque_data.size(); i++) {
        float x = start_x + i * (slot_width + spacing) + slot_width/2;
        bool is_front = (i == 0);
        bool is_rear = (i == state.deque_data.size() - 1);
        
        bool highlight = false;
        if (time - state.last_action_time < 1.0f) {
            if (is_front && is_front_op) highlight = true;
            if (is_rear && is_back_op) highlight = true;
        }

        float pulse = highlight ? (1.0f + 0.4f * sin(time * 8.0f)) : 1.0f;
        ImU32 boxCol = IM_COL32(100, 50, 150, 220); // Темно-фіолетові блоки
        ImU32 borderCol = IM_COL32(200, 100, 255, 255);
        float borderThickness = 2.0f;

        if (highlight) {
            borderThickness = 4.0f * pulse;
            borderCol = IM_COL32(50, 255, 100, 255); // Зелений пульс
        }

        DrawNode(draw_list, ImVec2(x, start_y), slot_width, std::to_string(state.deque_data[i]), boxCol, borderCol, IM_COL32(255, 255, 255, 255), borderThickness, false);

        // Підписи з обох боків
        if (is_front) draw_list->AddText(ImGui::GetFont(), 16.0f, ImVec2(x - 30.0f, start_y + 65.0f), IM_COL32(50, 255, 150, 255), "<- FRONT");
        if (is_rear) draw_list->AddText(ImGui::GetFont(), 16.0f, ImVec2(x - 25.0f, start_y - 80.0f), IM_COL32(255, 150, 50, 255), "BACK ->");
    }
    ImGui::Dummy(ImVec2(start_x + tunnel_w, canvas_size.y));
}

// =========================================================================
// ВІЗУАЛІЗАТОР БІНАРНИХ ДЕРЕВ (Лаби 18-19)
// =========================================================================

// Рекурсивна функція малювання вузлів дерева
void DrawTreeRecursive(AppState& state, ImDrawList* draw_list, TreeNode* node, ImVec2 center, float h_spacing, float v_spacing, float time, int last_log_type) {
    if (!node) return;

    float node_radius = 25.0f; // Радіус кружечка вузла

    // 1. Малюємо лінії до нащадків (щоб вони були ПІД кружечками)
    if (node->left) {
        ImVec2 child_pos = ImVec2(center.x - h_spacing, center.y + v_spacing);
        draw_list->AddLine(center, child_pos, IM_COL32(100, 210, 255, 150), 3.0f); // Неонова гілка
        DrawTreeRecursive(state, draw_list, node->left, child_pos, h_spacing * 0.5f, v_spacing, time, last_log_type);
    }
    if (node->right) {
        ImVec2 child_pos = ImVec2(center.x + h_spacing, center.y + v_spacing);
        draw_list->AddLine(center, child_pos, IM_COL32(100, 210, 255, 150), 3.0f); // Неонова гілка
        DrawTreeRecursive(state, draw_list, node->right, child_pos, h_spacing * 0.5f, v_spacing, time, last_log_type);
    }

    // 2. Визначаємо кольори поточного вузла
    bool active = (node->data == state.tree_active_val);
    bool matches_input = (node->data == state.input_value);

    ImU32 boxCol = IM_COL32(34, 100, 170, 255);
    ImU32 borderCol = IM_COL32(100, 210, 255, 255);
    float borderThickness = 2.0f;

    // Підсвітка при дії
    if (active && (time - state.last_action_time < 1.5f)) {
        float pulse = 1.0f + 0.3f * sin(time * 8.0f);
        borderThickness = 4.0f * pulse;
        if (last_log_type == 1) { // Успіх (Зелений)
            borderCol = IM_COL32(50, 255, 100, 255); boxCol = IM_COL32(30, 150, 60, 255);
        } else if (last_log_type == 3) { // Помилка/Видалення (Червоний)
            borderCol = IM_COL32(255, 50, 50, 255); boxCol = IM_COL32(180, 40, 40, 255);
        } else { // Інше (Помаранчевий)
            borderCol = IM_COL32(255, 150, 50, 255); boxCol = IM_COL32(150, 80, 30, 255);
        }
    } 
    // Жовта підсвітка при введі числа
    else if (matches_input) {
        borderCol = IM_COL32(255, 215, 90, 255);
        borderThickness = 3.0f;
    }

    // 3. Малюємо сам кружечок вузла
    draw_list->AddCircleFilled(center, node_radius, boxCol);
    draw_list->AddCircle(center, node_radius, borderCol, 0, borderThickness);

    // 4. Малюємо текст (значення) по центру кружечка
    std::string text = std::to_string(node->data);
    ImVec2 text_size = ImGui::GetFont()->CalcTextSizeA(16.0f, FLT_MAX, 0.0f, text.c_str());
    draw_list->AddText(ImGui::GetFont(), 16.0f, ImVec2(center.x - text_size.x * 0.5f, center.y - text_size.y * 0.5f), IM_COL32(255, 255, 255, 255), text.c_str());

    // 5. ДОДАТКОВА ФІЧА: Баланс-фактор для AVL-дерева
    if (state.current_mode == AppMode::AVL_TREE) {
        int h_left = node->left ? node->left->height : 0;
        int h_right = node->right ? node->right->height : 0;
        int bal = h_left - h_right;
        
        std::string bal_str = "B: " + std::to_string(bal);
        // Якщо баланс виходить за норму (не -1, 0, 1), світимо червоним, інакше рожевим
        ImU32 bal_color = (std::abs(bal) > 1) ? IM_COL32(255, 50, 50, 255) : IM_COL32(255, 150, 200, 255);
        
        draw_list->AddText(ImGui::GetFont(), 13.0f, ImVec2(center.x + node_radius + 5.0f, center.y - node_radius - 10.0f), bal_color, bal_str.c_str());
    }
}

// Головна функція, яку ми викликаємо
void RenderTree(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size) {
    if (!state.bst_root) {
        ImGui::SetCursorScreenPos(ImVec2(canvas_pos.x + 50.0f, canvas_pos.y + 50.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Дерево порожнє. Вставте кілька елементів.");
        return;
    }

    // Стартові координати для кореня (по центру екрану зверху)
    float start_x = canvas_pos.x + canvas_size.x / 2.0f;
    float start_y = canvas_pos.y + 60.0f;
    
    // Відступи між рівнями та вузлами
    float initial_h_spacing = std::max(150.0f, canvas_size.x / 4.0f); // Наскільки широко розходяться перші гілки
    float v_spacing = 80.0f; // Висота одного рівня

    int last_log_type = state.logs.empty() ? 0 : state.logs.back().type;
    float time = (float)ImGui::GetTime();

    // Запускаємо рекурсію малювання!
    DrawTreeRecursive(state, draw_list, state.bst_root, ImVec2(start_x, start_y), initial_h_spacing, v_spacing, time, last_log_type);

    // Змушуємо з'явитися скролбари, якщо дерево розростеться
    ImGui::Dummy(ImVec2(canvas_size.x * 1.5f, canvas_size.y * 1.5f));
}

// =========================================================================
// ДИСПЕТЧЕР ВІЗУАЛІЗАЦІЙ (Викликається з ui.cpp)
// =========================================================================
void RenderDataStructure(AppState& state) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 canvas_pos = ImGui::GetCursorScreenPos();
    ImVec2 canvas_size = ImGui::GetContentRegionAvail();

    if (canvas_size.x < 100 || canvas_size.y < 100) return;

    if (state.current_mode == AppMode::HASH_TABLES) {
        RenderHashTable(state, draw_list, canvas_pos, canvas_size);
    } else if (state.current_mode == AppMode::LINKED_LISTS) { 
        RenderLinkedLists(state, draw_list, canvas_pos, canvas_size); 
    } else if (state.current_mode == AppMode::STACKS) { 
        RenderStacks(state, draw_list, canvas_pos, canvas_size); 
    } else if (state.current_mode == AppMode::QUEUES) { 
        RenderQueues(state, draw_list, canvas_pos, canvas_size); 
    } else if (state.current_mode == AppMode::PRIORITY_QUEUE) {
        RenderPQueue(state, draw_list, canvas_pos, canvas_size);
    } else if (state.current_mode == AppMode::DEQUE) {
        RenderDeque(state, draw_list, canvas_pos, canvas_size);
    } else if (state.current_mode == AppMode::BST_TREE || state.current_mode == AppMode::AVL_TREE) {
        RenderTree(state, draw_list, canvas_pos, canvas_size);
    }
}

// =========================================================================
// ПАНЕЛЬ КОДУ (Збережена твоя краса для майбутнього)
// =========================================================================
void RenderCodePanel(AppState& state) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    
    // --- МАЛЮЄМО "ШАПКУ" ЯК У macOS ---
    draw_list->AddCircleFilled(ImVec2(p.x + 12, p.y + 12), 6.0f, IM_COL32(255, 95, 86, 255));  // Red
    draw_list->AddCircleFilled(ImVec2(p.x + 32, p.y + 12), 6.0f, IM_COL32(255, 189, 46, 255)); // Yellow
    draw_list->AddCircleFilled(ImVec2(p.x + 52, p.y + 12), 6.0f, IM_COL32(39, 201, 63, 255));  // Green
    ImGui::Dummy(ImVec2(0, 25)); 

    ImVec4 col_keyword = ImVec4(0.86f, 0.44f, 0.84f, 1.0f); 
    ImVec4 col_normal  = ImVec4(0.9f, 0.9f, 0.9f, 1.0f);    

    if (state.current_mode == AppMode::HASH_TABLES) {
        ImGui::Text(" Файл: hash_table.cpp");
        ImGui::Separator(); ImGui::Spacing();
        ImGui::TextColored(col_keyword, "int "); ImGui::SameLine(0, 0);
        ImGui::TextColored(col_normal, "HashFunction(int key) {");
        ImGui::TextColored(col_normal, "    const double A = 0.618033;");
        ImGui::TextColored(col_normal, "    double frac = (key * A) - floor(key * A);");
        ImGui::TextColored(col_keyword, "    return "); ImGui::SameLine(0, 0);
        ImGui::TextColored(col_normal, "(int)(TABLE_SIZE * frac);");
        ImGui::TextColored(col_normal, "}");
    } else {
        ImGui::TextColored(col_normal, "// Очікує реалізації...");
    }
}

