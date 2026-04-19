#ifndef RBTREE_MAP_H
#define RBTREE_MAP_H

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { RED, BLACK } Color;

typedef struct RBNode {
    int key;
    char* value;
    Color color;
    struct RBNode* left;
    struct RBNode* right;
    struct RBNode* parent;
} RBNode;

typedef struct {
    RBNode* root;
    int size;
} RBTreeMap;

RBTreeMap* rbtree_create();
void rbtree_destroy(RBTreeMap* map);
void rbtree_insert(RBTreeMap* map, int key, const char* value);
char* rbtree_search(RBTreeMap* map, int key);
int rbtree_erase(RBTreeMap* map, int key);
void rbtree_inorder(RBTreeMap* map, void (*callback)(int, const char*));
int rbtree_height(RBTreeMap* map);
void rbtree_visualize(RBTreeMap* map, const char* filename);

#endif