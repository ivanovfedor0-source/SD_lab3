#ifndef BTREE_MAP_H
#define BTREE_MAP_H

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BTREE_ORDER 3 

typedef struct BTreeNode {
    int* keys;
    char** values;
    struct BTreeNode** children;
    int num_keys;
    int leaf;
} BTreeNode;

typedef struct {
    BTreeNode* root;
    int size;
} BTreeMap;

BTreeMap* btree_create();
void btree_destroy(BTreeMap* map);
void btree_insert(BTreeMap* map, int key, const char* value);
char* btree_search(BTreeMap* map, int key);
int btree_erase(BTreeMap* map, int key);
void btree_inorder(BTreeMap* map, void (*callback)(int, const char*));
int btree_height(BTreeMap* map);
void btree_visualize(BTreeMap* map, const char* filename);

#endif