#include "avl_algo.h"
#include "imgui.h"
#include <algorithm>

void AVLLog(AppState& state, const std::string& msg, int type = 0) {
    state.logs.push_back({msg, type, false});
}

int GetHeight(TreeNode* node) {
    if (!node) return 0;
    return node->height;
}

int GetBalance(TreeNode* node) {
    if (!node) return 0;
    return GetHeight(node->left) - GetHeight(node->right);
}

// Праве обертання
TreeNode* RightRotate(TreeNode* y, AppState& state) {
    TreeNode* x = y->left;
    TreeNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = std::max(GetHeight(y->left), GetHeight(y->right)) + 1;
    x->height = std::max(GetHeight(x->left), GetHeight(x->right)) + 1;

    AVLLog(state, "[System] Дисбаланс! Виконано ПРАВИЙ оберт навколо вузла " + std::to_string(y->data), 2);
    return x;
}

// Ліве обертання
TreeNode* LeftRotate(TreeNode* x, AppState& state) {
    TreeNode* y = x->right;
    TreeNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = std::max(GetHeight(x->left), GetHeight(x->right)) + 1;
    y->height = std::max(GetHeight(y->left), GetHeight(y->right)) + 1;

    AVLLog(state, "[System] Дисбаланс! Виконано ЛІВИЙ оберт навколо вузла " + std::to_string(x->data), 2);
    return y;
}

// Вставка з балансуванням
TreeNode* InsertAVL(TreeNode* node, int value, AppState& state) {
    if (!node) {
        state.tree_node_count++;
        return new TreeNode(value);
    }

    if (value < node->data)
        node->left = InsertAVL(node->left, value, state);
    else if (value > node->data)
        node->right = InsertAVL(node->right, value, state);
    else {
        AVLLog(state, "[Warning] Вузол " + std::to_string(value) + " вже існує!", 2);
        return node;
    }

    // Оновлюємо висоту предка
    node->height = 1 + std::max(GetHeight(node->left), GetHeight(node->right));
    
    // Перевіряємо баланс
    int balance = GetBalance(node);

    // 1. Left Left Case
    if (balance > 1 && value < node->left->data) return RightRotate(node, state);
    // 2. Right Right Case
    if (balance < -1 && value > node->right->data) return LeftRotate(node, state);
    // 3. Left Right Case
    if (balance > 1 && value > node->left->data) {
        node->left = LeftRotate(node->left, state);
        return RightRotate(node, state);
    }
    // 4. Right Left Case
    if (balance < -1 && value < node->right->data) {
        node->right = RightRotate(node->right, state);
        return LeftRotate(node, state);
    }

    return node;
}

void AVLInsert(AppState& state, int value) {
    state.last_action_time = ImGui::GetTime();
    state.tree_active_val = value;
    int old_count = state.tree_node_count;
    
    state.bst_root = InsertAVL(state.bst_root, value, state);
    
    if (state.tree_node_count > old_count) 
        AVLLog(state, "[Success] AVL: Вставлено вузол " + std::to_string(value) + " та збалансовано", 1);
}

// Допоміжна функція для пошуку вузла з мінімальним значенням
TreeNode* GetMinValueNode(TreeNode* node) {
    TreeNode* current = node;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

TreeNode* DeleteAVL(TreeNode* root, int value, AppState& state) {
    // 1. Стандартне видалення як у BST
    if (root == nullptr) return root;

    if (value < root->data)
        root->left = DeleteAVL(root->left, value, state);
    else if (value > root->data)
        root->right = DeleteAVL(root->right, value, state);
    else {
        // Вузол з одним нащадком або без них
        if ((root->left == nullptr) || (root->right == nullptr)) {
            TreeNode* temp = root->left ? root->left : root->right;

            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else
                *root = *temp; 

            delete temp;
            state.tree_node_count--;
        } else {
            // Вузол з двома нащадками: беремо найменшого в правому піддереві
            TreeNode* temp = GetMinValueNode(root->right);
            root->data = temp->data;
            root->right = DeleteAVL(root->right, temp->data, state);
        }
    }

    if (root == nullptr) return root;

    // 2. Оновлення висоти
    root->height = 1 + std::max(GetHeight(root->left), GetHeight(root->right));

    // 3. Балансування
    int balance = GetBalance(root);

    // Left Left Case
    if (balance > 1 && GetBalance(root->left) >= 0)
        return RightRotate(root, state);

    // Left Right Case
    if (balance > 1 && GetBalance(root->left) < 0) {
        root->left = LeftRotate(root->left, state);
        return RightRotate(root, state);
    }

    // Right Right Case
    if (balance < -1 && GetBalance(root->right) <= 0)
        return LeftRotate(root, state);

    // Right Left Case
    if (balance < -1 && GetBalance(root->right) > 0) {
        root->right = RightRotate(root->right, state);
        return LeftRotate(root, state);
    }

    return root;
}

void AVLDelete(AppState& state, int value) {
    state.last_action_time = ImGui::GetTime();
    state.tree_active_val = value;
    int old_count = state.tree_node_count;
    
    state.bst_root = DeleteAVL(state.bst_root, value, state);
    
    if (state.tree_node_count < old_count)
        AVLLog(state, "[Success] AVL: Видалено вузол " + std::to_string(value) + " та проведено ребалансування", 1);
    else
        AVLLog(state, "[Error] AVL: Вузол " + std::to_string(value) + " не знайдено", 3);
}