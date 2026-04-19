#define _CRT_SECURE_NO_WARNINGS
#include "bst_map.h"

BSTMap* bst_create() {
    BSTMap* map = (BSTMap*)malloc(sizeof(BSTMap));
    if (map) {
        map->root = NULL;
        map->size = 0;
    }
    return map;
}

static void bst_free_node(BSTNode* node) {
    if (!node) return;
    bst_free_node(node->left);
    bst_free_node(node->right);
    if (node->value) free(node->value);
    free(node);
}

void bst_destroy(BSTMap* map) {
    if (!map) return;
    bst_free_node(map->root);
    free(map);
}

static BSTNode* bst_create_node(int key, const char* value) {
    BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
    if (!node) return NULL;

    node->key = key;
    node->value = (char*)malloc(strlen(value) + 1);
    if (node->value) strcpy(node->value, value);
    node->left = node->right = NULL;
    return node;
}

static BSTNode* bst_insert_rec(BSTNode* node, int key, const char* value, int* inserted) {
    if (!node) {
        *inserted = 1;
        return bst_create_node(key, value);
    }

    if (key < node->key) {
        node->left = bst_insert_rec(node->left, key, value, inserted);
    }
    else if (key > node->key) {
        node->right = bst_insert_rec(node->right, key, value, inserted);
    }
    else {
        if (node->value) free(node->value);
        node->value = (char*)malloc(strlen(value) + 1);
        if (node->value) strcpy(node->value, value);
        *inserted = 0;
    }
    return node;
}

void bst_insert(BSTMap* map, int key, const char* value) {
    if (!map) return;
    int inserted = 0;
    map->root = bst_insert_rec(map->root, key, value, &inserted);
    if (inserted) map->size++;
}

static char* bst_search_rec(BSTNode* node, int key) {
    if (!node) return NULL;
    if (key < node->key) return bst_search_rec(node->left, key);
    if (key > node->key) return bst_search_rec(node->right, key);
    return node->value;
}

char* bst_search(BSTMap* map, int key) {
    if (!map) return NULL;
    return bst_search_rec(map->root, key);
}

static BSTNode* bst_find_min(BSTNode* node) {
    while (node && node->left) node = node->left;
    return node;
}

static BSTNode* bst_erase_rec(BSTNode* node, int key, int* erased) {
    if (!node) return NULL;

    if (key < node->key) {
        node->left = bst_erase_rec(node->left, key, erased);
    }
    else if (key > node->key) {
        node->right = bst_erase_rec(node->right, key, erased);
    }
    else {
        *erased = 1;
        if (!node->left) {
            BSTNode* temp = node->right;
            if (node->value) free(node->value);
            free(node);
            return temp;
        }
        if (!node->right) {
            BSTNode* temp = node->left;
            if (node->value) free(node->value);
            free(node);
            return temp;
        }

        BSTNode* min_node = bst_find_min(node->right);
        node->key = min_node->key;
        if (node->value) free(node->value);
        node->value = (char*)malloc(strlen(min_node->value) + 1);
        if (node->value) strcpy(node->value, min_node->value);
        node->right = bst_erase_rec(node->right, min_node->key, erased);
    }
    return node;
}

int bst_erase(BSTMap* map, int key) {
    if (!map) return 0;
    int erased = 0;
    map->root = bst_erase_rec(map->root, key, &erased);
    if (erased) map->size--;
    return erased;
}

static void bst_inorder_rec(BSTNode* node, void (*callback)(int, const char*)) {
    if (!node) return;
    bst_inorder_rec(node->left, callback);
    callback(node->key, node->value);
    bst_inorder_rec(node->right, callback);
}

void bst_inorder(BSTMap* map, void (*callback)(int, const char*)) {
    if (!map) return;
    bst_inorder_rec(map->root, callback);
}

static int bst_height_rec(BSTNode* node) {
    if (!node) return 0;
    int left_h = bst_height_rec(node->left);
    int right_h = bst_height_rec(node->right);
    return (left_h > right_h ? left_h : right_h) + 1;
}

int bst_height(BSTMap* map) {
    if (!map) return 0;
    return bst_height_rec(map->root);
}

static void bst_visualize_rec(FILE* fp, BSTNode* node) {
    if (!node) return;

    if (node->left) {
        fprintf(fp, "    \"%d\" -> \"%d\";\n", node->key, node->left->key);
        bst_visualize_rec(fp, node->left);
    }
    if (node->right) {
        fprintf(fp, "    \"%d\" -> \"%d\";\n", node->key, node->right->key);
        bst_visualize_rec(fp, node->right);
    }
}

void bst_visualize(BSTMap* map, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return;

    fprintf(fp, "digraph BST {\n");
    fprintf(fp, "    node [shape=circle, style=filled, fillcolor=lightblue];\n");

    if (map->root) {
        bst_visualize_rec(fp, map->root);
    }

    fprintf(fp, "}\n");
    fclose(fp);
}