#ifndef BST_MAP_H
#define BST_MAP_H

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct BSTNode {
    int key;
    char* value;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

typedef struct {
    BSTNode* root;
    int size;
} BSTMap;

BSTMap* bst_create();
void bst_destroy(BSTMap* map);

void bst_insert(BSTMap* map, int key, const char* value);
char* bst_search(BSTMap* map, int key);
int bst_erase(BSTMap* map, int key);
void bst_inorder(BSTMap* map, void (*callback)(int, const char*));

int bst_height(BSTMap* map);
void bst_visualize(BSTMap* map, const char* filename);

#endif