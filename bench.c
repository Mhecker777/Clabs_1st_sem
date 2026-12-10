#include <stdio.h>
#include <stdlib.h>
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

    printf("n,bubble_ms,heap_ms\n");

    for (size_t f = 0; f < num_files; f++) {
        size_t n = 0;
        int *arr = load_array_from_file(files[f], &n);
        if (!arr) {
            fprintf(stderr, "Не удалось прочитать файл: %s\n", files[f]);
            return 1;
        }

        Deque dq;
        deque_init(&dq);
        for (size_t i = 0; i < n; i++) {
            if (!deque_push_back(&dq, arr[i])) {
                fprintf(stderr, "Ошибка памяти\n");
                deque_free(&dq);
                free(arr);
                return 1;
            }
        }

        clock_t start = clock();
        deque_bubble_sort(&dq);
        clock_t end = clock();
        double bubble_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

        start = clock();
        heap_sort(arr, n);
        end = clock();
        double heap_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

        printf("%zu,%.3f,%.3f\n", n, bubble_ms, heap_ms);

        deque_free(&dq);
        free(arr);
    }

    return 0;
}