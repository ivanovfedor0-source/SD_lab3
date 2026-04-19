#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "bst_map.h"
#include "btree_map.h"
#include "rbtree_map.h"

// Структура для хранения результатов
typedef struct {
    double insert_time;
    double search_time;
    double delete_time;
    int height;
} TestResult;

// Функция для замера времени
double get_time() {
    LARGE_INTEGER frequency, time;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&time);
    return (double)time.QuadPart / (double)frequency.QuadPart;
}

// Генерация случайного массива ключей
int* generate_random_keys(int n) {
    int* keys = (int*)malloc(sizeof(int) * n);
    if (!keys) return NULL;
    for (int i = 0; i < n; i++) {
        keys[i] = rand() % (n * 10);
    }
    return keys;
}

// Генерация отсортированного массива ключей
int* generate_sorted_keys(int n) {
    int* keys = (int*)malloc(sizeof(int) * n);
    if (!keys) return NULL;
    for (int i = 0; i < n; i++) {
        keys[i] = i;
    }
    return keys;
}

// Генерация массива значений
char** generate_values(int n) {
    char** values = (char**)malloc(sizeof(char*) * n);
    if (!values) return NULL;
    for (int i = 0; i < n; i++) {
        values[i] = (char*)malloc(20);
        if (values[i]) {
            sprintf(values[i], "val_%d", i);
        }
    }
    return values;
}

// Освобождение памяти значений
void free_values(char** values, int n) {
    if (!values) return;
    for (int i = 0; i < n; i++) {
        if (values[i]) free(values[i]);
    }
    free(values);
}

// Тестирование BST (поэлементное)
TestResult test_bst(int* keys, char** values, int n) {
    TestResult result = { 0 };
    if (!keys || !values) return result;

    BSTMap* map = bst_create();
    if (!map) return result;

    // Вставка поэлементно
    double start = get_time();
    for (int i = 0; i < n; i++) {
        bst_insert(map, keys[i], values[i]);
    }
    result.insert_time = get_time() - start;

    // Поиск поэлементно
    start = get_time();
    for (int i = 0; i < n; i++) {
        bst_search(map, keys[i]);
    }
    result.search_time = get_time() - start;

    // Удаление поэлементно (удаляем каждый второй)
    start = get_time();
    for (int i = 0; i < n; i += 2) {
        bst_erase(map, keys[i]);
    }
    result.delete_time = get_time() - start;

    result.height = bst_height(map);
    bst_destroy(map);

    return result;
}

// Тестирование B-дерева (поэлементное)
TestResult test_btree(int* keys, char** values, int n) {
    TestResult result = { 0 };
    if (!keys || !values) return result;

    BTreeMap* map = btree_create();
    if (!map) return result;

    // Вставка поэлементно
    double start = get_time();
    for (int i = 0; i < n; i++) {
        btree_insert(map, keys[i], values[i]);
    }
    result.insert_time = get_time() - start;

    // Поиск поэлементно
    start = get_time();
    for (int i = 0; i < n; i++) {
        btree_search(map, keys[i]);
    }
    result.search_time = get_time() - start;

    // Удаление поэлементно
    start = get_time();
    for (int i = 0; i < n; i += 2) {
        btree_erase(map, keys[i]);
    }
    result.delete_time = get_time() - start;

    result.height = btree_height(map);
    btree_destroy(map);

    return result;
}

// Тестирование красно-чёрного дерева (поэлементное)
TestResult test_rbtree(int* keys, char** values, int n) {
    TestResult result = { 0 };
    if (!keys || !values) return result;

    RBTreeMap* map = rbtree_create();
    if (!map) return result;

    // Вставка поэлементно
    double start = get_time();
    for (int i = 0; i < n; i++) {
        rbtree_insert(map, keys[i], values[i]);
    }
    result.insert_time = get_time() - start;

    // Поиск поэлементно
    start = get_time();
    for (int i = 0; i < n; i++) {
        rbtree_search(map, keys[i]);
    }
    result.search_time = get_time() - start;

    // Удаление поэлементно
    start = get_time();
    for (int i = 0; i < n; i += 2) {
        rbtree_erase(map, keys[i]);
    }
    result.delete_time = get_time() - start;

    result.height = rbtree_height(map);
    rbtree_destroy(map);

    return result;
}

// Вывод результатов в виде таблицы
void print_test_results(const char* data_type, int n,
    TestResult bst, TestResult btree, TestResult rbtree) {
    printf("\n");
    printf("============================================================\n");
    printf("Тип данных: %s\n", data_type);
    printf("Количество элементов: %d\n", n);
    printf("============================================================\n");
    printf("          | ВСТАВКА    | ПОИСК      | УДАЛЕНИЕ   | ВЫСОТА\n");
    printf("----------|------------|------------|------------|--------\n");
    printf("BST       | %9.4f с | %9.4f с | %9.4f с | %6d\n",
        bst.insert_time, bst.search_time, bst.delete_time, bst.height);
    printf("B-дерево  | %9.4f с | %9.4f с | %9.4f с | %6d\n",
        btree.insert_time, btree.search_time, btree.delete_time, btree.height);
    printf("RB-дерево | %9.4f с | %9.4f с | %9.4f с | %6d\n",
        rbtree.insert_time, rbtree.search_time, rbtree.delete_time, rbtree.height);
    printf("============================================================\n");
}

// Сохранение результатов в файл
void save_results_to_file(const char* filename, int n,
    TestResult bst_rand, TestResult btree_rand, TestResult rbtree_rand,
    TestResult bst_sorted, TestResult btree_sorted, TestResult rbtree_sorted) {

    FILE* f = fopen(filename, "w");
    if (!f) {
        printf("Ошибка сохранения файла\n");
        return;
    }

    fprintf(f, "============================================================\n");
    fprintf(f, "     РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ ПРОИЗВОДИТЕЛЬНОСТИ\n");
    fprintf(f, "============================================================\n");
    fprintf(f, "Количество элементов: %d\n", n);
    fprintf(f, "Порядок B-дерева: %d\n", BTREE_ORDER);
    fprintf(f, "\n");

    fprintf(f, "============================================================\n");
    fprintf(f, "СЛУЧАЙНЫЕ ДАННЫЕ\n");
    fprintf(f, "============================================================\n");
    fprintf(f, "Дерево      | ВСТАВКА(с) | ПОИСК(с)   | УДАЛЕНИЕ(с) | ВЫСОТА\n");
    fprintf(f, "------------|------------|------------|-------------|--------\n");
    fprintf(f, "BST         | %10.4f | %10.4f | %11.4f | %6d\n",
        bst_rand.insert_time, bst_rand.search_time, bst_rand.delete_time, bst_rand.height);
    fprintf(f, "B-дерево    | %10.4f | %10.4f | %11.4f | %6d\n",
        btree_rand.insert_time, btree_rand.search_time, btree_rand.delete_time, btree_rand.height);
    fprintf(f, "RB-дерево   | %10.4f | %10.4f | %11.4f | %6d\n",
        rbtree_rand.insert_time, rbtree_rand.search_time, rbtree_rand.delete_time, rbtree_rand.height);

    fprintf(f, "\n");
    fprintf(f, "============================================================\n");
    fprintf(f, "ОТСОРТИРОВАННЫЕ ДАННЫЕ\n");
    fprintf(f, "============================================================\n");
    fprintf(f, "Дерево      | ВСТАВКА(с) | ПОИСК(с)   | УДАЛЕНИЕ(с) | ВЫСОТА\n");
    fprintf(f, "------------|------------|------------|-------------|--------\n");
    fprintf(f, "BST         | %10.4f | %10.4f | %11.4f | %6d\n",
        bst_sorted.insert_time, bst_sorted.search_time, bst_sorted.delete_time, bst_sorted.height);
    fprintf(f, "B-дерево    | %10.4f | %10.4f | %11.4f | %6d\n",
        btree_sorted.insert_time, btree_sorted.search_time, btree_sorted.delete_time, btree_sorted.height);
    fprintf(f, "RB-дерево   | %10.4f | %10.4f | %11.4f | %6d\n",
        rbtree_sorted.insert_time, rbtree_sorted.search_time, rbtree_sorted.delete_time, rbtree_sorted.height);

    fclose(f);
    printf("\nРезультаты сохранены в файл: %s\n", filename);
}

// Главная функция тестирования
void run_test_mode() {
    int n;
    int num_tests = 1;

    printf("\n========================================\n");
    printf("     ТЕСТИРОВАНИЕ ПРОИЗВОДИТЕЛЬНОСТИ\n");
    printf("========================================\n");
    printf("Порядок B-дерева: %d\n", BTREE_ORDER);
    printf("Рекомендуемый диапазон N: 10 - 10000\n");
    printf("\n");

    // Ввод количества элементов
    printf("Введите количество элементов для тестирования: ");
    if (scanf("%d", &n) != 1) {
        while (getchar() != '\n');
        printf("Ошибка ввода\n");
        return;
    }
    while (getchar() != '\n');

    if (n <= 0) {
        printf("Количество элементов должно быть больше 0\n");
        return;
    }

    if (n > 100000) {
        printf("Ошибка: максимальное значение N = 100000\n");
        return;
    }

    if (n > 10000) {
        printf("Предупреждение: N > 10000 может работать долго!\n");
        printf("Продолжить? (1 - да, 0 - нет): ");
        int confirm;
        if (scanf("%d", &confirm) != 1 || confirm != 1) {
            printf("Тестирование отменено\n");
            return;
        }
        while (getchar() != '\n');
    }

    printf("\nКоличество элементов: %d\n", n);
    printf("Количество прогонов: %d\n\n", num_tests);

    // ========== ТЕСТ 1: СЛУЧАЙНЫЕ ДАННЫЕ ==========
    printf("************************************************************\n");
    printf("*                    ТЕСТ 1: СЛУЧАЙНЫЕ ДАННЫЕ              *\n");
    printf("************************************************************\n");

    printf("\n[ГЕНЕРАЦИЯ] Случайных данных для N=%d...\n", n);

    int* keys_rand = generate_random_keys(n);
    char** values_rand = generate_values(n);

    if (!keys_rand || !values_rand) {
        printf("Ошибка выделения памяти\n");
        return;
    }

    TestResult bst_result_rand = { 0 }, btree_result_rand = { 0 }, rbtree_result_rand = { 0 };

    for (int t = 0; t < num_tests; t++) {
        printf("\nПрогон %d...\n", t + 1);

        printf("  Тестирование BST...\n");
        TestResult bst = test_bst(keys_rand, values_rand, n);

        printf("  тестирование b-дерева...\n");
        TestResult btree = test_btree(keys_rand, values_rand, n);

        printf("  тестирование rb-дерева...\n");
        TestResult rbtree = test_rbtree(keys_rand, values_rand, n);

        bst_result_rand.insert_time += bst.insert_time;
        bst_result_rand.search_time += bst.search_time;
        bst_result_rand.delete_time += bst.delete_time;
        bst_result_rand.height += bst.height;

        btree_result_rand.insert_time += btree.insert_time;
        btree_result_rand.search_time += btree.search_time;
        btree_result_rand.delete_time += btree.delete_time;
        btree_result_rand.height += btree.height;

        rbtree_result_rand.insert_time += rbtree.insert_time;
        rbtree_result_rand.search_time += rbtree.search_time;
        rbtree_result_rand.delete_time += rbtree.delete_time;
        rbtree_result_rand.height += rbtree.height;
    }

    bst_result_rand.insert_time /= num_tests;
    bst_result_rand.search_time /= num_tests;
    bst_result_rand.delete_time /= num_tests;
    bst_result_rand.height /= num_tests;

    btree_result_rand.insert_time /= num_tests;
    btree_result_rand.search_time /= num_tests;
    btree_result_rand.delete_time /= num_tests;
    btree_result_rand.height /= num_tests;

    rbtree_result_rand.insert_time /= num_tests;
    rbtree_result_rand.search_time /= num_tests;
    rbtree_result_rand.delete_time /= num_tests;
    rbtree_result_rand.height /= num_tests;

    print_test_results("СЛУЧАЙНЫЕ", n, bst_result_rand, btree_result_rand, rbtree_result_rand);

    free(keys_rand);
    free_values(values_rand, n);

    // ========== ТЕСТ 2: ОТСОРТИРОВАННЫЕ ДАННЫЕ ==========
    printf("\n\n");
    printf("************************************************************\n");
    printf("*                  ТЕСТ 2: ОТСОРТИРОВАННЫЕ ДАННЫЕ          *\n");
    printf("************************************************************\n");

    printf("\n[ГЕНЕРАЦИЯ] Отсортированных данных для N=%d...\n", n);

    int* keys_sorted = generate_sorted_keys(n);
    char** values_sorted = generate_values(n);

    if (!keys_sorted || !values_sorted) {
        printf("Ошибка выделения памяти\n");
        return;
    }

    TestResult bst_result_sorted = { 0 }, btree_result_sorted = { 0 }, rbtree_result_sorted = { 0 };

    for (int t = 0; t < num_tests; t++) {
        printf("\nПрогон %d...\n", t + 1);

        printf("  Тестирование BST...\n");
        TestResult bst = test_bst(keys_sorted, values_sorted, n);

        printf("  Тестирование B-дерева...\n");
        TestResult btree = test_btree(keys_sorted, values_sorted, n);

        printf("  Тестирование RB-дерева...\n");
        TestResult rbtree = test_rbtree(keys_sorted, values_sorted, n);

        bst_result_sorted.insert_time += bst.insert_time;
        bst_result_sorted.search_time += bst.search_time;
        bst_result_sorted.delete_time += bst.delete_time;
        bst_result_sorted.height += bst.height;

        btree_result_sorted.insert_time += btree.insert_time;
        btree_result_sorted.search_time += btree.search_time;
        btree_result_sorted.delete_time += btree.delete_time;
        btree_result_sorted.height += btree.height;

        rbtree_result_sorted.insert_time += rbtree.insert_time;
        rbtree_result_sorted.search_time += rbtree.search_time;
        rbtree_result_sorted.delete_time += rbtree.delete_time;
        rbtree_result_sorted.height += rbtree.height;
    }

    bst_result_sorted.insert_time /= num_tests;
    bst_result_sorted.search_time /= num_tests;
    bst_result_sorted.delete_time /= num_tests;
    bst_result_sorted.height /= num_tests;

    btree_result_sorted.insert_time /= num_tests;
    btree_result_sorted.search_time /= num_tests;
    btree_result_sorted.delete_time /= num_tests;
    btree_result_sorted.height /= num_tests;

    rbtree_result_sorted.insert_time /= num_tests;
    rbtree_result_sorted.search_time /= num_tests;
    rbtree_result_sorted.delete_time /= num_tests;
    rbtree_result_sorted.height /= num_tests;

    print_test_results("ОТСОРТИРОВАННЫЕ", n, bst_result_sorted, btree_result_sorted, rbtree_result_sorted);

    free(keys_sorted);
    free_values(values_sorted, n);

    // Сохраняем результаты в файл
    char filename[100];
    sprintf(filename, "test_results_N%d.txt", n);
    save_results_to_file(filename, n,
        bst_result_rand, btree_result_rand, rbtree_result_rand,
        bst_result_sorted, btree_result_sorted, rbtree_result_sorted);

    printf("\n");
    printf("============================================================\n");
    printf("     ТЕСТИРОВАНИЕ ЗАВЕРШЕНО\n");
    printf("============================================================\n");

    system("pause");
}