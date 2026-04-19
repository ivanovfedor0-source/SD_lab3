#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <locale.h>
#include "bst_map.h"
#include "btree_map.h"
#include "rbtree_map.h"

// В начале main.c после #include добавьте:
void run_test_mode(void);

// ==================== ОПРЕДЕЛЕНИЯ ====================

typedef enum {
    TREE_BST,
    TREE_BTREE,
    TREE_RBTREE
} TreeType;

// ==================== ОБЪЯВЛЕНИЯ ФУНКЦИЙ ====================

// Функции из tester.c
void run_test_mode(void);

// Функции для работы с деревьями
void print_element(int key, const char* value);
void clear_input_buffer(void);
void show_menu(void);
void visualize_with_options(TreeType type, void* map);
void show_height(TreeType type, void* map);
void run_tree_mode(void);

// ==================== ФУНКЦИИ ДЛЯ РАБОТЫ С ДЕРЕВЬЯМИ ====================

void print_element(int key, const char* value) {
    printf("  %d -> %s\n", key, value);
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void show_menu(void) {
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
    char dot_filename[100];
    char pdf_filename[100];
    char command[500];
    int choice;

    switch (type) {
    case TREE_BST:
        sprintf(dot_filename, "bst_tmp.dot");
        bst_visualize((BSTMap*)map, dot_filename);
        break;
    case TREE_BTREE:
        sprintf(dot_filename, "btree_tmp.dot");
        btree_visualize((BTreeMap*)map, dot_filename);
        break;
    case TREE_RBTREE:
        sprintf(dot_filename, "rbtree_tmp.dot");
        rbtree_visualize((RBTreeMap*)map, dot_filename);
        break;
    }

    printf("\n.dot файл сохранён: %s\n", dot_filename);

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

    sprintf(pdf_filename, "%s.pdf", dot_filename);
    remove(pdf_filename);

    sprintf(command, "dot -Tpdf %s -o %s 2>nul", dot_filename, pdf_filename);
    printf("Генерация PDF...\n");
    system(command);

    if (choice == 2) {
        sprintf(command, "start %s", pdf_filename);
        system(command);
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

void run_tree_mode(void) {
    TreeType current_type;
    void* map = NULL;
    int choice, key;
    char value[256];

    printf("\n========================================\n");
    printf("     РАБОТА С ДЕРЕВЬЯМИ\n");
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
            printf("\nЗавершение работы с деревом...\n");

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
            printf("Финальная визуализация сохранена в файл: %s\n", dot_filename);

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

            printf("Возврат в главное меню...\n");
            return;

        default:
            printf("Неверный выбор. Попробуйте снова.\n");
        }
    }
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================

int main(void) {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned int)time(NULL));

    printf("\n");
    printf("============================================================\n");
    printf("     РЕАЛИЗАЦИЯ MAP НА ОСНОВЕ ДЕРЕВЬЕВ ПОИСКА\n");
    printf("============================================================\n");
    printf("\n");
    printf("Выберите режим работы:\n");
    printf("1. Тестирование производительности (замеры времени)\n");
    printf("2. Работа с деревьями (вставка, поиск, удаление)\n");
    printf("0. Выход\n");
    printf("==========================\n");
    printf("Ваш выбор: ");

    int mode;
    if (scanf("%d", &mode) != 1) {
        clear_input_buffer();
        printf("Ошибка ввода\n");
        return 1;
    }
    clear_input_buffer();

    switch (mode) {
    case 1:
        run_test_mode();
        break;
    case 2:
        run_tree_mode();
        break;
    case 0:
        printf("До свидания!\n");
        return 0;
    default:
        printf("Неверный выбор. Завершение программы.\n");
        return 1;
    }

    return 0;
}