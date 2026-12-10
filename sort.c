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