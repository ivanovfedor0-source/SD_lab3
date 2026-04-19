#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h> 
#include "bst_map.h"
#include <windows.h> 
#include "btree_map.h"
#include "rbtree_map.h"

typedef enum {
    TREE_BST,
    TREE_BTREE,
    TREE_RBTREE
} TreeType;

void print_element(int key, const char* value) {
    printf("  %d -> %s\n", key, value);
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void show_menu() {
    printf("\n========== МЕНЮ ==========\n");
    printf("1. Вставить пару (ключ/значение)\n");
    printf("2. Поиск по ключу\n");
    printf("3. Удалить по ключу\n");
    printf("4. Вывести все элементы (по возрастанию)\n");
    printf("5. Показать высоту дерева\n");
    printf("6. Визуализировать текущее состояние\n");
    printf("0. Выход\n");
    printf("==========================\n");
    printf("Выберите действие: ");
}

void visualize_with_options(TreeType type, void* map) {
    char filename[100];
    char command[1000];
    char pdf_filename[100];
    int choice;

    char dot_path[] = "\"C:\\Program Files\\GraphViz\\bin\\dot.exe\"";

    switch (type) {
    case TREE_BST:
        sprintf(filename, "bst_tmp.dot");
        bst_visualize((BSTMap*)map, filename);
        break;
    case TREE_BTREE:
        sprintf(filename, "btree_tmp.dot");
        btree_visualize((BTreeMap*)map, filename);
        break;
    case TREE_RBTREE:
        sprintf(filename, "rbtree_tmp.dot");
        rbtree_visualize((RBTreeMap*)map, filename);
        break;
    }

    printf("\n.dot файл сохранён: %s\n", filename);

    printf("\nВыберите действие:\n");
    printf("1. Создать PDF\n");
    printf("2. Создать и открыть PDF\n");
    printf("0. Отмена\n");
    printf("Ваш выбор: ");

    if (scanf("%d", &choice) != 1) {
        clear_input_buffer();
        printf("Ошибка ввода\n");
        return;
    }
    clear_input_buffer();

    if (choice == 0) {
        printf("Отмена\n");
        return;
    }

    if (choice != 1 && choice != 2) {
        printf("Неверный выбор\n");
        return;
    }

    sprintf(pdf_filename, "%s.pdf", filename);
    remove(pdf_filename);

    FILE* bat = fopen("create_pdf.bat", "w");
    if (bat) {
        fprintf(bat, "@echo off\n");
        fprintf(bat, "cd /d C:\\FDR\\C\\SD_lab3\\SD_lab3\n");
        fprintf(bat, "if exist \"%s\" del \"%s\"\n", pdf_filename, pdf_filename);
        fprintf(bat, "%s -Tpdf %s -o %s\n", dot_path, filename, pdf_filename);
        if (choice == 2) {
            fprintf(bat, "start \"\" \"%s\"\n", pdf_filename);
        }
        fprintf(bat, "del create_pdf.bat\n");
        fclose(bat);

        printf("Генерация PDF...\n");
        system("create_pdf.bat");
        printf("PDF создан: %s\n", pdf_filename);
    }
    else {
        printf("Ошибка создания bat файла\n");
    }
}

void show_height(TreeType type, void* map) {
    int height = 0;
    switch (type) {
    case TREE_BST:
        height = bst_height((BSTMap*)map);
        break;
    case TREE_BTREE:
        height = btree_height((BTreeMap*)map);
        break;
    case TREE_RBTREE:
        height = rbtree_height((RBTreeMap*)map);
        break;
    }
    printf("\nВысота дерева: %d\n", height);
}

int main() {
    setlocale(LC_ALL, "Russian");


    TreeType current_type;
    void* map = NULL;
    int choice, key;
    char value[256];

    printf("========================================\n");
    printf("     РЕАЛИЗАЦИЯ MAP НА ОСНОВЕ ДЕРЕВЬЕВ      \n");
    printf("========================================\n");
    printf("Выберите тип дерева:\n");
    printf("1. BST (обычное дерево поиска)\n");
    printf("2. B-дерево (порядок %d)\n", BTREE_ORDER);
    printf("3. Красно-чёрное дерево\n");
    printf("Ваш выбор: ");

    int tree_choice;
    if (scanf("%d", &tree_choice) != 1) {
        clear_input_buffer();
        printf("Ошибка ввода. Используется BST дерево.\n");
        tree_choice = 1;
    }
    clear_input_buffer();

    switch (tree_choice) {
    case 1:
        map = bst_create();
        current_type = TREE_BST;
        printf("\nИнициализировано BST дерево\n");
        break;
    case 2:
        map = btree_create();
        current_type = TREE_BTREE;
        printf("\nИнициализировано B-дерево (порядок %d)\n", BTREE_ORDER);
        break;
    case 3:
        map = rbtree_create();
        current_type = TREE_RBTREE;
        printf("\nИнициализировано красно-чёрное дерево\n");
        break;
    default:
        map = bst_create();
        current_type = TREE_BST;
        printf("\nНеверный выбор. Инициализировано BST дерево\n");
    }

    printf("\nРаботаем с выбранным деревом...\n");

    while (1) {
        show_menu();
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Ошибка ввода\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
        case 1: 
            printf("Введите ключ (целое число): ");
            if (scanf("%d", &key) != 1) {
                clear_input_buffer();
                printf("Ошибка: неверный ключ\n");
                break;
            }
            printf("Введите значение (строка): ");
            scanf("%255s", value);

            switch (current_type) {
            case TREE_BST:
                bst_insert((BSTMap*)map, key, value);
                break;
            case TREE_BTREE:
                btree_insert((BTreeMap*)map, key, value);
                break;
            case TREE_RBTREE:
                rbtree_insert((RBTreeMap*)map, key, value);
                break;
            }
            printf("Элемент вставлен\n");
            break;

        case 2:
            printf("Введите ключ для поиска: ");
            if (scanf("%d", &key) != 1) {
                clear_input_buffer();
                printf("Ошибка: неверный ключ\n");
                break;
            }

            char* found = NULL;
            switch (current_type) {
            case TREE_BST:
                found = bst_search((BSTMap*)map, key);
                break;
            case TREE_BTREE:
                found = btree_search((BTreeMap*)map, key);
                break;
            case TREE_RBTREE:
                found = rbtree_search((RBTreeMap*)map, key);
                break;
            }

            if (found) {
                printf("Найдено: ключ %d -> значение %s\n", key, found);
            }
            else {
                printf("Ключ %d не найден\n", key);
            }
            break;

        case 3: 
            printf("Введите ключ для удаления: ");
            if (scanf("%d", &key) != 1) {
                clear_input_buffer();
                printf("Ошибка: неверный ключ\n");
                break;
            }

            int erased = 0;
            switch (current_type) {
            case TREE_BST:
                erased = bst_erase((BSTMap*)map, key);
                break;
            case TREE_BTREE:
                erased = btree_erase((BTreeMap*)map, key);
                break;
            case TREE_RBTREE:
                erased = rbtree_erase((RBTreeMap*)map, key);
                break;
            }

            if (erased) {
                printf("Элемент с ключом %d удалён\n", key);
            }
            else {
                printf("Ключ %d не найден\n", key);
            }
            break;

        case 4:
            printf("\nЭлементы в порядке возрастания ключей:\n");
            switch (current_type) {
            case TREE_BST:
                bst_inorder((BSTMap*)map, print_element);
                break;
            case TREE_BTREE:
                btree_inorder((BTreeMap*)map, print_element);
                break;
            case TREE_RBTREE:
                rbtree_inorder((RBTreeMap*)map, print_element);
                break;
            }
            break;

        case 5:
            show_height(current_type, map);
            break;

        case 6:
            visualize_with_options(current_type, map);
            break;

        case 0:
            printf("\nЗавершение работы...\n");

            char dot_filename[100];
            switch (current_type) {
            case TREE_BST:
                sprintf(dot_filename, "bst_final.dot");
                bst_visualize((BSTMap*)map, dot_filename);
                break;
            case TREE_BTREE:
                sprintf(dot_filename, "btree_final.dot");
                btree_visualize((BTreeMap*)map, dot_filename);
                break;
            case TREE_RBTREE:
                sprintf(dot_filename, "rbtree_final.dot");
                rbtree_visualize((RBTreeMap*)map, dot_filename);
                break;
            }

            printf("\nФинальная визуализация сохранена в файл: %s\n", dot_filename);
            printf("\nДля создания PDF выполните в командной строке:\n");
            printf("cd /d C:\\FDR\\C\\SD_lab3\\SD_lab3\n");
            printf("dot -Tpdf %s -o %s.pdf\n", dot_filename, dot_filename);

            switch (current_type) {
            case TREE_BST:
                bst_destroy((BSTMap*)map);
                break;
            case TREE_BTREE:
                btree_destroy((BTreeMap*)map);
                break;
            case TREE_RBTREE:
                rbtree_destroy((RBTreeMap*)map);
                break;
            }
            return 0;

        default:
            printf("Неверный выбор. Попробуйте снова.\n");
        }
    }

    return 0;
}