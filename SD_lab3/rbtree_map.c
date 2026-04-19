#define _CRT_SECURE_NO_WARNINGS
#include "rbtree_map.h"

RBTreeMap* rbtree_create() {
    RBTreeMap* map = (RBTreeMap*)malloc(sizeof(RBTreeMap));
    if (map) {
        map->root = NULL;
        map->size = 0;
    }
    return map;
}

static void rbtree_free_node(RBNode* node) {
    if (!node) return;
    rbtree_free_node(node->left);
    rbtree_free_node(node->right);
    if (node->value) free(node->value);
    free(node);
}

void rbtree_destroy(RBTreeMap* map) {
    if (!map) return;
    rbtree_free_node(map->root);
    free(map);
}

static RBNode* rbtree_create_node(int key, const char* value, Color color, RBNode* parent) {
    RBNode* node = (RBNode*)malloc(sizeof(RBNode));
    if (!node) return NULL;

    node->key = key;
    node->value = (char*)malloc(strlen(value) + 1);
    if (node->value) strcpy(node->value, value);
    node->color = color;
    node->left = node->right = NULL;
    node->parent = parent;
    return node;
}

static void rbtree_left_rotate(RBTreeMap* map, RBNode* x) {
    RBNode* y = x->right;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    y->parent = x->parent;
    if (!x->parent) map->root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

static void rbtree_right_rotate(RBTreeMap* map, RBNode* y) {
    RBNode* x = y->left;
    y->left = x->right;
    if (x->right) x->right->parent = y;
    x->parent = y->parent;
    if (!y->parent) map->root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;
    x->right = y;
    y->parent = x;
}

static void rbtree_fix_insert(RBTreeMap* map, RBNode* z) {
    while (z->parent && z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            RBNode* y = z->parent->parent->right;
            if (y && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else {
                if (z == z->parent->right) {
                    z = z->parent;
                    rbtree_left_rotate(map, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rbtree_right_rotate(map, z->parent->parent);
            }
        }
        else {
            RBNode* y = z->parent->parent->left;
            if (y && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rbtree_right_rotate(map, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rbtree_left_rotate(map, z->parent->parent);
            }
        }
    }
    map->root->color = BLACK;
}

static RBNode* rbtree_insert_rec(RBTreeMap* map, RBNode* node, int key, const char* value, int* inserted, RBNode* parent) {
    if (!node) {
        *inserted = 1;
        return rbtree_create_node(key, value, RED, parent);
    }

    if (key < node->key) {
        node->left = rbtree_insert_rec(map, node->left, key, value, inserted, node);
    }
    else if (key > node->key) {
        node->right = rbtree_insert_rec(map, node->right, key, value, inserted, node);
    }
    else {
        if (node->value) free(node->value);
        node->value = (char*)malloc(strlen(value) + 1);
        if (node->value) strcpy(node->value, value);
        *inserted = 0;
    }
    return node;
}

void rbtree_insert(RBTreeMap* map, int key, const char* value) {
    if (!map) return;
    int inserted = 0;
    map->root = rbtree_insert_rec(map, map->root, key, value, &inserted, NULL);
    if (inserted) {
        map->size++;

        RBNode* z = map->root;
        while (z) {
            if (key < z->key) z = z->left;
            else if (key > z->key) z = z->right;
            else break;
        }
        if (z) rbtree_fix_insert(map, z);
    }
}

static RBNode* rbtree_search_rec(RBNode* node, int key) {
    if (!node) return NULL;
    if (key < node->key) return rbtree_search_rec(node->left, key);
    if (key > node->key) return rbtree_search_rec(node->right, key);
    return node;
}

char* rbtree_search(RBTreeMap* map, int key) {
    if (!map) return NULL;
    RBNode* node = rbtree_search_rec(map->root, key);
    return node ? node->value : NULL;
}

static RBNode* rbtree_minimum(RBNode* node) {
    while (node && node->left) node = node->left;
    return node;
}

static void rbtree_transplant(RBTreeMap* map, RBNode* u, RBNode* v) {
    if (!u->parent) map->root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    if (v) v->parent = u->parent;
}

static void rbtree_fix_erase(RBTreeMap* map, RBNode* x) {
    while (x != map->root && (!x || x->color == BLACK)) {
        if (x == x->parent->left) {
            RBNode* w = x->parent->right;
            if (w && w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rbtree_left_rotate(map, x->parent);
                w = x->parent->right;
            }
            if (w && (!w->left || w->left->color == BLACK) &&
                (!w->right || w->right->color == BLACK)) {
                w->color = RED;
                x = x->parent;
            }
            else {
                if (w && (!w->right || w->right->color == BLACK)) {
                    if (w->left) w->left->color = BLACK;
                    w->color = RED;
                    rbtree_right_rotate(map, w);
                    w = x->parent->right;
                }
                if (w) {
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    if (w->right) w->right->color = BLACK;
                    rbtree_left_rotate(map, x->parent);
                }
                x = map->root;
            }
        }
        else {
            RBNode* w = x->parent->left;
            if (w && w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rbtree_right_rotate(map, x->parent);
                w = x->parent->left;
            }
            if (w && (!w->right || w->right->color == BLACK) &&
                (!w->left || w->left->color == BLACK)) {
                w->color = RED;
                x = x->parent;
            }
            else {
                if (w && (!w->left || w->left->color == BLACK)) {
                    if (w->right) w->right->color = BLACK;
                    w->color = RED;
                    rbtree_left_rotate(map, w);
                    w = x->parent->left;
                }
                if (w) {
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    if (w->left) w->left->color = BLACK;
                    rbtree_right_rotate(map, x->parent);
                }
                x = map->root;
            }
        }
    }
    if (x) x->color = BLACK;
}

int rbtree_erase(RBTreeMap* map, int key) {
    if (!map) return 0;

    RBNode* z = rbtree_search_rec(map->root, key);
    if (!z) return 0;

    RBNode* y = z;
    RBNode* x = NULL;
    Color y_original_color = y->color;

    if (!z->left) {
        x = z->right;
        rbtree_transplant(map, z, z->right);
    }
    else if (!z->right) {
        x = z->left;
        rbtree_transplant(map, z, z->left);
    }
    else {
        y = rbtree_minimum(z->right);
        y_original_color = y->color;
        x = y->right;
        if (y->parent == z) {
            if (x) x->parent = y;
        }
        else {
            rbtree_transplant(map, y, y->right);
            y->right = z->right;
            if (y->right) y->right->parent = y;
        }
        rbtree_transplant(map, z, y);
        y->left = z->left;
        if (y->left) y->left->parent = y;
        y->color = z->color;
    }

    if (z->value) free(z->value);
    free(z);
    map->size--;

    if (y_original_color == BLACK && x) {
        rbtree_fix_erase(map, x);
    }

    return 1;
}

static void rbtree_inorder_rec(RBNode* node, void (*callback)(int, const char*)) {
    if (!node) return;
    rbtree_inorder_rec(node->left, callback);
    callback(node->key, node->value);
    rbtree_inorder_rec(node->right, callback);
}

void rbtree_inorder(RBTreeMap* map, void (*callback)(int, const char*)) {
    if (!map) return;
    rbtree_inorder_rec(map->root, callback);
}

static int rbtree_height_rec(RBNode* node) {
    if (!node) return 0;
    int left_h = rbtree_height_rec(node->left);
    int right_h = rbtree_height_rec(node->right);
    return (left_h > right_h ? left_h : right_h) + 1;
}

int rbtree_height(RBTreeMap* map) {
    if (!map) return 0;
    return rbtree_height_rec(map->root);
}

static void rbtree_visualize_rec(FILE* fp, RBNode* node) {
    if (!node) return;

    const char* color_name = (node->color == RED) ? "red" : "black";
    const char* font_color = (node->color == RED) ? "black" : "white";
    fprintf(fp, "    \"%d\" [label=\"%d\", style=filled, fillcolor=%s, fontcolor=%s];\n",
        node->key, node->key, color_name, font_color);

    if (node->left) {
        fprintf(fp, "    \"%d\" -> \"%d\";\n", node->key, node->left->key);
        rbtree_visualize_rec(fp, node->left);
    }
    if (node->right) {
        fprintf(fp, "    \"%d\" -> \"%d\";\n", node->key, node->right->key);
        rbtree_visualize_rec(fp, node->right);
    }
}

void rbtree_visualize(RBTreeMap* map, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return;

    fprintf(fp, "digraph RBTree {\n");
    fprintf(fp, "    node [shape=circle];\n");

    if (map->root) {
        rbtree_visualize_rec(fp, map->root);
    }

    fprintf(fp, "}\n");
    fclose(fp);
}