#pragma once
#include "static.h"

std::string FormatNum(int val, int sys);
void DrawNode(ImDrawList* draw_list, ImVec2 center, float size, const std::string& text, 
              ImU32 box_col, ImU32 border_col, ImU32 text_col, float border_thickness, 
              bool arrow_right = false, bool arrow_down = false);
void RenderHashTable(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size);
void RenderLinkedLists(AppState& state, ImDrawList* draw_list, ImVec2 canvas_pos, ImVec2 canvas_size);
void RenderDataStructure(AppState& state);
void RenderCodePanel(AppState& state);