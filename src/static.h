#pragma once
#include <vector>
#include <string>

// Перелік усіх наших тем (Лабораторних)
enum class AppMode {
    HASH_TABLES,    // Лаби 11-12
    LINKED_LISTS,   // Лаби 13-14
    STACKS,         // Лаба 15
    QUEUES,          // Лаба 16
    PRIORITY_QUEUE, // Лаба 17 (Пріоритетна черга)
    DEQUE,          // Лаба 17 (Дек)
    BST_TREE,       // Лаба 18 (Дерева)
    AVL_TREE        // Лаба 19 (AVL)
};

// Структура для запису логу
struct LogEntry {
    std::string message;
    int type; // 0 = Info (синій), 1 = Success (зелений), 2 = Warning/Collision (жовтий), 3 = Error (червоний)
    bool is_detailed; // Чи показувати цей лог тільки якщо увімкнені "Детальні логи"
};

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
    int height; // Знадобиться для 19 лаби (AVL)
    TreeNode(int val) : data(val), left(nullptr), right(nullptr), height(1) {}
};

struct AppState {
    // ==========================================
    // --- ГЛОБАЛЬНІ НАЛАШТУВАННЯ ---
    // ==========================================
    AppMode current_mode = AppMode::HASH_TABLES;
    double current_time = 0.0;
    
    // Логування
    std::vector<LogEntry> logs;
    bool show_detailed_logs = true;
    int input_value = 0;
    int input_priority = 1; 

    // Анімації та інтерфейс
    double last_action_time = 0.0; // Для пульсації при останній дії
    bool enable_neon_style = false;
    
    int hash_table_size = 11;
    int hash_method = 0; // 0 - Відкрита адресація, 1 - Ланцюжки
    
    std::vector<int> hash_open_table = std::vector<int>(11, 0);
    std::vector<bool> hash_open_used = std::vector<bool>(11, false);
    std::vector<std::vector<int>> hash_chain_table = std::vector<std::vector<int>>(11);
    
    int active_hash_index = -1; // Для підсвітки під час пошуку/вставки
    int hash_collision_count = 0;
    
    std::vector<int> linked_list; // Візуальне представлення нашого списку
    int active_list_index = -1;   // Який вузол зараз підсвічувати
    
    int list_type = 0;

    std::vector<int> stack_data;
    
    std::vector<int> queue_data;

    struct PNodeData { int value; int priority; };
    std::vector<PNodeData> pqueue_data; // Для пріоритетної черги
    std::vector<int> deque_data;        // Для Дека

    TreeNode* bst_root = nullptr;
    int tree_node_count = 0;
    int tree_active_val = -1; // Значення, яке зараз підсвічується
    std::string traversal_result = ""; // Рядок для виводу результатів обходу
};