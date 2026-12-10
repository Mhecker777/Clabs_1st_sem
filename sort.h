#ifndef SORT_H
#define SORT_H

#include "deque.h"
#include <stddef.h>

void deque_bubble_sort(Deque *dq);
void heap_sort(int *arr, size_t n);

#endif