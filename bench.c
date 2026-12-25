#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "deque.h"
#include "sort.h"

static int *load_array_from_file(const char *filename, size_t *out_n) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return NULL;
    }

    size_t count = 0;
    int tmp;
    while (fscanf(fp, "%d", &tmp) == 1) {
        count++;
    }

    if (count == 0) {
        fclose(fp);
        return NULL;
    }

    int *arr = malloc(count * sizeof(int));
    if (!arr) {
        fclose(fp);
        return NULL;
    }

    rewind(fp);
    for (size_t i = 0; i < count; i++) {
        if (fscanf(fp, "%d", &arr[i]) != 1) {
            free(arr);
            fclose(fp);
            return NULL;
        }
    }

    fclose(fp);
    *out_n = count;
    return arr;
}

int main(void) {
    const char *files[] = {
        "tests/data_100.txt",
        "tests/data_500.txt",
        "tests/data_1000.txt",
        "tests/data_2500.txt",
        "tests/data_5000.txt",
        "tests/data_10000.txt",
        "tests/data_20000.txt"
    };
    size_t num_files = sizeof(files) / sizeof(files[0]);
    const int runs = 5;

    printf("n,bubble_ms,heap_ms\n");

    for (size_t f = 0; f < num_files; f++) {
        size_t n = 0;
        int *arr = load_array_from_file(files[f], &n);
        if (!arr) {
            fprintf(stderr, "Не удалось прочитать файл: %s\n", files[f]);
            return 1;
        }

        int *work_arr = malloc(n * sizeof(int));
        if (!work_arr) {
            fprintf(stderr, "Ошибка памяти\n");
            free(arr);
            return 1;
        }

        double total_bubble_ms = 0.0;
        double total_heap_ms = 0.0;

        for (int r = 0; r < runs; r++) {
            Deque dq;
            deque_init(&dq);
            for (size_t i = 0; i < n; i++) {
                Node *node = deque_create_node(arr[i]);
                if (!node || !deque_push_back(&dq, node)) {
                    fprintf(stderr, "Ошибка памяти\n");
                    free(node);
                    deque_free(&dq);
                    free(work_arr);
                    free(arr);
                    return 1;
                }
            }

            clock_t start = clock();
            deque_bubble_sort(&dq);
            clock_t end = clock();
            total_bubble_ms += (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
            deque_free(&dq);

            memcpy(work_arr, arr, n * sizeof(int));
            start = clock();
            heap_sort(work_arr, n);
            end = clock();
            total_heap_ms += (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
        }

        printf("%zu,%.3f,%.3f\n", n, total_bubble_ms / runs, total_heap_ms / runs);

        free(work_arr);
        free(arr);
    }

    return 0;
}