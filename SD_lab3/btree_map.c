#define _CRT_SECURE_NO_WARNINGS
#include "btree_map.h"

BTreeMap* btree_create() {
    BTreeMap* map = (BTreeMap*)malloc(sizeof(BTreeMap));
    if (map) {
        map->root = NULL;
        map->size = 0;
    }
    return map;
}

static void btree_free_node(BTreeNode* node) {
    if (!node) return;

    if (!node->leaf) {
        for (int i = 0; i <= node->num_keys; i++) {
            btree_free_node(node->children[i]);
        }
    }

    for (int i = 0; i < node->num_keys; i++) {
        if (node->values[i]) free(node->values[i]);
    }

    if (node->keys) free(node->keys);
    if (node->values) free(node->values);
    if (node->children) free(node->children);
    free(node);
}

void btree_destroy(BTreeMap* map) {
    if (!map) return;
    if (map->root) btree_free_node(map->root);
    free(map);
}

static BTreeNode* btree_create_node(int leaf) {
    BTreeNode* node = (BTreeNode*)malloc(sizeof(BTreeNode));
    if (!node) return NULL;

    node->keys = (int*)malloc(sizeof(int) * (2 * BTREE_ORDER - 1));
    node->values = (char**)malloc(sizeof(char*) * (2 * BTREE_ORDER - 1));
    node->children = (BTreeNode**)malloc(sizeof(BTreeNode*) * (2 * BTREE_ORDER));
    node->num_keys = 0;
    node->leaf = leaf;

    for (int i = 0; i < 2 * BTREE_ORDER - 1; i++) {
        node->values[i] = NULL;
    }

    return node;
}

char* btree_search(BTreeMap* map, int key) {
    if (!map || !map->root) return NULL;

    BTreeNode* node = map->root;
    while (node) {
        int i = 0;
        while (i < node->num_keys && key > node->keys[i]) i++;

        if (i < node->num_keys && key == node->keys[i]) {
            return node->values[i];
        }

        if (node->leaf) return NULL;
        node = node->children[i];
    }
    return NULL;
}

static void btree_split_child(BTreeNode* parent, int i, BTreeNode* child) {
    BTreeNode* new_child = btree_create_node(child->leaf);
    new_child->num_keys = BTREE_ORDER - 1;

    for (int j = 0; j < BTREE_ORDER - 1; j++) {
        new_child->keys[j] = child->keys[j + BTREE_ORDER];
        new_child->values[j] = child->values[j + BTREE_ORDER];
        child->values[j + BTREE_ORDER] = NULL;
    }

    if (!child->leaf) {
        for (int j = 0; j < BTREE_ORDER; j++) {
            new_child->children[j] = child->children[j + BTREE_ORDER];
        }
    }

    child->num_keys = BTREE_ORDER - 1;

    for (int j = parent->num_keys; j >= i + 1; j--) {
        parent->children[j + 1] = parent->children[j];
    }
    parent->children[i + 1] = new_child;

    for (int j = parent->num_keys - 1; j >= i; j--) {
        parent->keys[j + 1] = parent->keys[j];
        parent->values[j + 1] = parent->values[j];
    }

    parent->keys[i] = child->keys[BTREE_ORDER - 1];
    parent->values[i] = child->values[BTREE_ORDER - 1];
    parent->num_keys++;
}

static void btree_insert_nonfull(BTreeNode* node, int key, const char* value) {
    int i = node->num_keys - 1;

    if (node->leaf) {
        while (i >= 0 && node->keys[i] > key) {
            node->keys[i + 1] = node->keys[i];
            node->values[i + 1] = node->values[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->values[i + 1] = (char*)malloc(strlen(value) + 1);
        if (node->values[i + 1]) strcpy(node->values[i + 1], value);
        node->num_keys++;
    }
    else {
        while (i >= 0 && node->keys[i] > key) i--;
        i++;

        if (node->children[i]->num_keys == 2 * BTREE_ORDER - 1) {
            btree_split_child(node, i, node->children[i]);
            if (node->keys[i] < key) i++;
        }
        btree_insert_nonfull(node->children[i], key, value);
    }
}

void btree_insert(BTreeMap* map, int key, const char* value) {
    if (!map) return;

    if (btree_search(map, key)) {
        return;
    }

    if (!map->root) {
        map->root = btree_create_node(1);
        map->root->keys[0] = key;
        map->root->values[0] = (char*)malloc(strlen(value) + 1);
        if (map->root->values[0]) strcpy(map->root->values[0], value);
        map->root->num_keys = 1;
        map->size++;
        return;
    }

    if (map->root->num_keys == 2 * BTREE_ORDER - 1) {
        BTreeNode* new_root = btree_create_node(0);
        new_root->children[0] = map->root;
        btree_split_child(new_root, 0, map->root);
        map->root = new_root;
        btree_insert_nonfull(map->root, key, value);
    }
    else {
        btree_insert_nonfull(map->root, key, value);
    }
    map->size++;
}

static void btree_merge(BTreeNode* node, int idx) {
    BTreeNode* left = node->children[idx];
    BTreeNode* right = node->children[idx + 1];

    // Берём ключ из родителя
    left->keys[left->num_keys] = node->keys[idx];
    left->values[left->num_keys] = (char*)malloc(strlen(node->values[idx]) + 1);
    strcpy(left->values[left->num_keys], node->values[idx]);
    left->num_keys++;

    // Копируем ключи из правого узла
    for (int i = 0; i < right->num_keys; i++) {
        left->keys[left->num_keys + i] = right->keys[i];
        left->values[left->num_keys + i] = (char*)malloc(strlen(right->values[i]) + 1);
        strcpy(left->values[left->num_keys + i], right->values[i]);
    }

    // Копируем детей
    if (!left->leaf) {
        for (int i = 0; i <= right->num_keys; i++) {
            left->children[left->num_keys + i] = right->children[i];
        }
    }

    left->num_keys += right->num_keys;

    // Сдвигаем ключи в родителе
    for (int i = idx; i < node->num_keys - 1; i++) {
        node->keys[i] = node->keys[i + 1];
        node->values[i] = node->values[i + 1];
        node->children[i + 1] = node->children[i + 2];
    }

    node->num_keys--;

    // Очищаем правый узел
    for (int i = 0; i < right->num_keys; i++) {
        if (right->values[i]) free(right->values[i]);
    }
    free(right->keys);
    free(right->values);
    free(right->children);
    free(right);
}

static void btree_borrow_from_left(BTreeNode* node, int idx) {
    BTreeNode* child = node->children[idx];
    BTreeNode* sibling = node->children[idx - 1];

    // Сдвигаем ключи в child
    for (int i = child->num_keys; i > 0; i--) {
        child->keys[i] = child->keys[i - 1];
        child->values[i] = child->values[i - 1];
    }
    if (!child->leaf) {
        for (int i = child->num_keys + 1; i > 0; i--) {
            child->children[i] = child->children[i - 1];
        }
    }

    // Берём ключ из родителя
    child->keys[0] = node->keys[idx - 1];
    child->values[0] = (char*)malloc(strlen(node->values[idx - 1]) + 1);
    strcpy(child->values[0], node->values[idx - 1]);
    child->num_keys++;

    // Обновляем ключ родителя из sibling
    node->keys[idx - 1] = sibling->keys[sibling->num_keys - 1];
    node->values[idx - 1] = (char*)malloc(strlen(sibling->values[sibling->num_keys - 1]) + 1);
    strcpy(node->values[idx - 1], sibling->values[sibling->num_keys - 1]);

    // Копируем ребёнка
    if (!child->leaf) {
        child->children[0] = sibling->children[sibling->num_keys];
    }

    sibling->num_keys--;
}

static void btree_borrow_from_right(BTreeNode* node, int idx) {
    BTreeNode* child = node->children[idx];
    BTreeNode* sibling = node->children[idx + 1];

    // Берём ключ из родителя
    child->keys[child->num_keys] = node->keys[idx];
    child->values[child->num_keys] = (char*)malloc(strlen(node->values[idx]) + 1);
    strcpy(child->values[child->num_keys], node->values[idx]);
    child->num_keys++;

    if (!child->leaf) {
        child->children[child->num_keys] = sibling->children[0];
    }

    // Обновляем ключ родителя из sibling
    node->keys[idx] = sibling->keys[0];
    node->values[idx] = (char*)malloc(strlen(sibling->values[0]) + 1);
    strcpy(node->values[idx], sibling->values[0]);

    // Сдвигаем ключи в sibling
    for (int i = 0; i < sibling->num_keys - 1; i++) {
        sibling->keys[i] = sibling->keys[i + 1];
        sibling->values[i] = sibling->values[i + 1];
    }
    if (!sibling->leaf) {
        for (int i = 0; i < sibling->num_keys; i++) {
            sibling->children[i] = sibling->children[i + 1];
        }
    }

    sibling->num_keys--;
}

static int btree_erase_rec(BTreeNode* node, int key) {
    if (!node) return 0;

    int i = 0;
    while (i < node->num_keys && key > node->keys[i]) i++;

    // Ключ найден в текущем узле
    if (i < node->num_keys && key == node->keys[i]) {
        if (node->leaf) {
            // Удаляем из листа
            free(node->values[i]);
            for (int j = i; j < node->num_keys - 1; j++) {
                node->keys[j] = node->keys[j + 1];
                node->values[j] = node->values[j + 1];
            }
            node->num_keys--;
            return 1;
        }
        else {
            BTreeNode* left_child = node->children[i];
            BTreeNode* right_child = node->children[i + 1];

            if (left_child->num_keys >= BTREE_ORDER) {
                // Берём предшественника
                BTreeNode* pred = left_child;
                while (!pred->leaf) pred = pred->children[pred->num_keys];
                free(node->values[i]);
                node->keys[i] = pred->keys[pred->num_keys - 1];
                node->values[i] = (char*)malloc(strlen(pred->values[pred->num_keys - 1]) + 1);
                strcpy(node->values[i], pred->values[pred->num_keys - 1]);
                return btree_erase_rec(left_child, node->keys[i]);
            }
            else if (right_child->num_keys >= BTREE_ORDER) {
                // Берём преемника
                BTreeNode* succ = right_child;
                while (!succ->leaf) succ = succ->children[0];
                free(node->values[i]);
                node->keys[i] = succ->keys[0];
                node->values[i] = (char*)malloc(strlen(succ->values[0]) + 1);
                strcpy(node->values[i], succ->values[0]);
                return btree_erase_rec(right_child, node->keys[i]);
            }
            else {
                // Сливаем
                btree_merge(node, i);
                return btree_erase_rec(left_child, key);
            }
        }
    }
    else {
        if (node->leaf) return 0;

        BTreeNode* child = node->children[i];

        if (child->num_keys == BTREE_ORDER - 1) {
            if (i > 0 && node->children[i - 1]->num_keys >= BTREE_ORDER) {
                btree_borrow_from_left(node, i);
            }
            else if (i < node->num_keys && node->children[i + 1]->num_keys >= BTREE_ORDER) {
                btree_borrow_from_right(node, i);
            }
            else {
                if (i < node->num_keys) {
                    btree_merge(node, i);
                }
                else {
                    btree_merge(node, i - 1);
                    child = node->children[i - 1];
                }
            }
        }
        return btree_erase_rec(child, key);
    }
}

int btree_erase(BTreeMap* map, int key) {
    if (!map || !map->root) return 0;

    int result = btree_erase_rec(map->root, key);
    if (result) {
        map->size--;
    }

    // Если корень стал пустым
    if (map->root && map->root->num_keys == 0) {
        BTreeNode* old_root = map->root;
        if (!map->root->leaf) {
            map->root = map->root->children[0];
        }
        else {
            map->root = NULL;
        }

        free(old_root->keys);
        free(old_root->values);
        free(old_root->children);
        free(old_root);
    }

    return result;
}

static void btree_inorder_rec(BTreeNode* node, void (*callback)(int, const char*)) {
    if (!node) return;

    for (int i = 0; i < node->num_keys; i++) {
        if (!node->leaf) btree_inorder_rec(node->children[i], callback);
        callback(node->keys[i], node->values[i]);
    }
    if (!node->leaf) btree_inorder_rec(node->children[node->num_keys], callback);
}

void btree_inorder(BTreeMap* map, void (*callback)(int, const char*)) {
    if (!map || !map->root) return;
    btree_inorder_rec(map->root, callback);
}

static int btree_height_rec(BTreeNode* node) {
    if (!node) return 0;
    if (node->leaf) return 1;
    return btree_height_rec(node->children[0]) + 1;
}

int btree_height(BTreeMap* map) {
    if (!map || !map->root) return 0;
    return btree_height_rec(map->root);
}

static void btree_visualize_rec(FILE* fp, BTreeNode* node, int* node_id) {
    if (!node) return;

    int current_id = *node_id;
    (*node_id)++;

    fprintf(fp, "    node%d [label=\"", current_id);
    for (int i = 0; i < node->num_keys; i++) {
        if (i > 0) fprintf(fp, "|");
        fprintf(fp, "%d", node->keys[i]);
    }
    fprintf(fp, "\", shape=record];\n");

    if (!node->leaf) {
        for (int i = 0; i <= node->num_keys; i++) {
            int child_id = *node_id;
            btree_visualize_rec(fp, node->children[i], node_id);
            fprintf(fp, "    node%d -> node%d;\n", current_id, child_id);
        }
    }
}

void btree_visualize(BTreeMap* map, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return;

    fprintf(fp, "digraph BTree {\n");
    fprintf(fp, "    node [shape=record, style=filled, fillcolor=lightgreen];\n");

    if (map->root) {
        int node_id = 0;
        btree_visualize_rec(fp, map->root, &node_id);
    }

    fprintf(fp, "}\n");
    fclose(fp);
}