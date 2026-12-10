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

    int swapped;
    Node *end = NULL;

    do {
        swapped = 0;
        Node *cur = dq->head;

        while (cur->next != end) {
            if (cur->value > cur->next->value) {
                swap_ints(&cur->value, &cur->next->value);
                swapped = 1;
            }
            cur = cur->next;
        }
        end = cur;
    } while (swapped);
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