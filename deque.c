#include "deque.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

void deque_init(Deque *dq) {
    if (!dq) {
        return;
    }
    dq->head = NULL;
    dq->tail = NULL;
    dq->size = 0;
}

int deque_is_empty(const Deque *dq) {
    return dq == NULL || dq->size == 0;
}

void deque_free(Deque *dq) {
    if (!dq) {
        return;
    }
    Node *cur = dq->head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    dq->head = NULL;
    dq->tail = NULL;
    dq->size = 0;
}

Node *deque_create_node(int value) {
    Node *node = malloc(sizeof(Node));
    if (!node) {
        return NULL;
    }
    node->value = value;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

int deque_push_front(Deque *dq, Node *node) {
    if (!dq || !node) {
        return 0;
    }
    node->prev = NULL;
    node->next = dq->head;

    if (dq->head != NULL) {
        dq->head->prev = node;
    } else {
        dq->tail = node;
    }
    dq->head = node;
    dq->size++;
    return 1;
}

int deque_push_back(Deque *dq, Node *node) {
    if (!dq || !node) {
        return 0;
    }
    node->next = NULL;
    node->prev = dq->tail;

    if (dq->tail != NULL) {
        dq->tail->next = node;
    } else {
        dq->head = node;
    }
    dq->tail = node;
    dq->size++;
    return 1;
}

Node *deque_pop_front(Deque *dq) {
    if (deque_is_empty(dq)) {
        return NULL;
    }
    Node *node = dq->head;
    dq->head = node->next;
    if (dq->head != NULL) {
        dq->head->prev = NULL;
    } else {
        dq->tail = NULL;
    }
    node->prev = NULL;
    node->next = NULL;
    dq->size--;
    return node;
}

Node *deque_pop_back(Deque *dq) {
    if (deque_is_empty(dq)) {
        return NULL;
    }
    Node *node = dq->tail;
    dq->tail = node->prev;
    if (dq->tail != NULL) {
        dq->tail->next = NULL;
    } else {
        dq->head = NULL;
    }
    node->prev = NULL;
    node->next = NULL;
    dq->size--;
    return node;
}

int deque_fill_from_string(Deque *dq, const char *str) {
    if (!dq || !str) {
        return 0;
    }
    deque_free(dq);

    const char *p = str;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }

        errno = 0;
        char *end = NULL;
        long val = strtol(p, &end, 10);
        if (end == p || errno == ERANGE || val < INT_MIN || val > INT_MAX) {
            deque_free(dq);
            return 0;
        }
        if (*end != '\0' && !isspace((unsigned char)*end)) {
            deque_free(dq);
            return 0;
        }

        Node *node = deque_create_node((int)val);
        if (!node || !deque_push_back(dq, node)) {
            free(node);
            deque_free(dq);
            return 0;
        }
        p = end;
    }

    if (dq->size == 0) {
        return 0;
    }
    return 1;
}