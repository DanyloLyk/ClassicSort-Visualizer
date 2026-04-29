#include "tree_algo.h"
#include "imgui.h"

void TreeLog(AppState& state, const std::string& msg, int type = 0) {
    state.logs.push_back({msg, type, false});
}

// --- Вставка ---
TreeNode* InsertNode(TreeNode* root, int value, AppState& state) {
    if (root == nullptr) {
        state.tree_node_count++;
        return new TreeNode(value);
    }
    if (value < root->data) root->left = InsertNode(root->left, value, state);
    else if (value > root->data) root->right = InsertNode(root->right, value, state);
    return root;
}

void BSTInsert(AppState& state, int value) {
    state.last_action_time = ImGui::GetTime();
    state.tree_active_val = value;
    int old_count = state.tree_node_count;
    state.bst_root = InsertNode(state.bst_root, value, state);
    
    if (state.tree_node_count > old_count) TreeLog(state, "[Success] Дерево: Вставлено вузол " + std::to_string(value), 1);
    else TreeLog(state, "[Warning] Дерево: Вузол " + std::to_string(value) + " вже існує!", 2);
}

// --- Пошук ---
bool SearchNode(TreeNode* root, int value) {
    if (root == nullptr) return false;
    if (root->data == value) return true;
    if (value < root->data) return SearchNode(root->left, value);
    return SearchNode(root->right, value);
}

void BSTSearch(AppState& state, int value) {
    state.last_action_time = ImGui::GetTime();
    state.tree_active_val = value;
    if (SearchNode(state.bst_root, value)) TreeLog(state, "[Success] Дерево: Знайдено вузол " + std::to_string(value), 1);
    else TreeLog(state, "[Error] Дерево: Вузол " + std::to_string(value) + " не знайдено!", 3);
}

// --- Видалення ---
TreeNode* FindMin(TreeNode* node) {
    while (node->left != nullptr) node = node->left;
    return node;
}

TreeNode* DeleteNode(TreeNode* root, int value, AppState& state) {
    if (root == nullptr) return root;
    if (value < root->data) root->left = DeleteNode(root->left, value, state);
    else if (value > root->data) root->right = DeleteNode(root->right, value, state);
    else {
        // Знайшли вузол
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root; state.tree_node_count--;
            return temp;
        } else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root; state.tree_node_count--;
            return temp;
        }
        TreeNode* temp = FindMin(root->right);
        root->data = temp->data;
        root->right = DeleteNode(root->right, temp->data, state);
    }
    return root;
}

void BSTDelete(AppState& state, int value) {
    state.last_action_time = ImGui::GetTime();
    state.tree_active_val = value;
    int old_count = state.tree_node_count;
    state.bst_root = DeleteNode(state.bst_root, value, state);
    if (state.tree_node_count < old_count) TreeLog(state, "[Success] Дерево: Видалено вузол " + std::to_string(value), 1);
    else TreeLog(state, "[Error] Дерево: Вузол " + std::to_string(value) + " не знайдено для видалення!", 3);
}

// --- Обходи ---
void InOrderHelper(TreeNode* root, std::string& res) {
    if (root == nullptr) return;
    InOrderHelper(root->left, res);
    res += std::to_string(root->data) + " ";
    InOrderHelper(root->right, res);
}
void BSTInOrder(AppState& state) {
    state.traversal_result = "";
    InOrderHelper(state.bst_root, state.traversal_result);
    TreeLog(state, "[Info] Симетричний обхід (InOrder): " + state.traversal_result, 0);
}

void PreOrderHelper(TreeNode* root, std::string& res) {
    if (root == nullptr) return;
    res += std::to_string(root->data) + " ";
    PreOrderHelper(root->left, res);
    PreOrderHelper(root->right, res);
}
void BSTPreOrder(AppState& state) {
    state.traversal_result = "";
    PreOrderHelper(state.bst_root, state.traversal_result);
    TreeLog(state, "[Info] Прямий обхід (PreOrder): " + state.traversal_result, 0);
}

void PostOrderHelper(TreeNode* root, std::string& res) {
    if (root == nullptr) return;
    PostOrderHelper(root->left, res);
    PostOrderHelper(root->right, res);
    res += std::to_string(root->data) + " ";
}
void BSTPostOrder(AppState& state) {
    state.traversal_result = "";
    PostOrderHelper(state.bst_root, state.traversal_result);
    TreeLog(state, "[Info] Зворотний обхід (PostOrder): " + state.traversal_result, 0);
}

// --- Очищення ---
void DestroyTree(TreeNode* root) {
    if (root == nullptr) return;
    DestroyTree(root->left);
    DestroyTree(root->right);
    delete root;
}
void BSTClear(AppState& state) {
    DestroyTree(state.bst_root);
    state.bst_root = nullptr;
    state.tree_node_count = 0;
    state.traversal_result = "";
    TreeLog(state, "[System] Дерево очищено.", 0);
}