#ifndef DEQUE_H
#define DEQUE_H

#include <stddef.h>

typedef struct Node {
    int value;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    size_t size;
} Deque;

void deque_init(Deque *dq);
void deque_free(Deque *dq);
int deque_is_empty(const Deque *dq);

Node *deque_create_node(int value);

int deque_push_front(Deque *dq, Node *node);
int deque_push_back(Deque *dq, Node *node);

Node *deque_pop_front(Deque *dq);
Node *deque_pop_back(Deque *dq);

int deque_fill_from_string(Deque *dq, const char *str);

#endif