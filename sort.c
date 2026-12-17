#include "sort.h"

static void swap_ints(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void deque_bubble_sort(Deque *dq) {
    if (!dq || dq->size < 2) {
        return;
    }

    size_t n = dq->size;
    for (size_t i = 0; i < n - 1; i++) {
        int swapped = 0;
        int cur;
        deque_pop_front(dq, &cur);

        for (size_t j = 0; j < n - 1 - i; j++) {
            int next;
            deque_pop_front(dq, &next);

            if (cur > next) {
                deque_push_back(dq, next);
                swapped = 1;
            } else {
                deque_push_back(dq, cur);
                cur = next;
            }
        }
        deque_push_back(dq, cur);

        for (size_t k = 0; k < i; k++) {
            int val;
            deque_pop_front(dq, &val);
            deque_push_back(dq, val);
        }

        if (!swapped) {
            break;
        }
    }
}

static void sift_down(int *arr, size_t n, size_t i) {
    while (1) {
        size_t largest = i;
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < n && arr[right] > arr[largest]) {
            largest = right;
        }
        if (largest == i) {
            break;
        }
        swap_ints(&arr[i], &arr[largest]);
        i = largest;
    }
}

void heap_sort(int *arr, size_t n) {
    if (!arr || n < 2) {
        return;
    }

    for (size_t i = n / 2; i > 0; i--) {
        sift_down(arr, n, i - 1);
    }

    for (size_t i = n - 1; i > 0; i--) {
        swap_ints(&arr[0], &arr[i]);
        sift_down(arr, i, 0);
    }
}