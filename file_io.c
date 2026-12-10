#include "file_io.h"
#include <stdio.h>

int file_write_deque(const char *filename, const Deque *dq, const char *mode) {
    if (!filename || !dq || !mode) {
        return 0;
    }

    FILE *fp = fopen(filename, mode);
    if (!fp) {
        return 0;
    }

    Node *cur = dq->head;
    while (cur != NULL) {
        fprintf(fp, "%d", cur->value);
        if (cur->next != NULL) {
            fprintf(fp, " ");
        }
        cur = cur->next;
    }
    fprintf(fp, "\n");

    fclose(fp);
    return 1;
}

int file_load_deques(const char *filename, Deque *original, Deque *sorted) {
    if (!filename || !original || !sorted) {
        return 0;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return 0;
    }

    char line1[4096];
    char line2[4096];

    if (!fgets(line1, sizeof(line1), fp) || !fgets(line2, sizeof(line2), fp)) {
        fclose(fp);
        return 0;
    }
    fclose(fp);

    if (!deque_fill_from_string(original, line1)) {
        return 0;
    }
    if (!deque_fill_from_string(sorted, line2)) {
        deque_free(original);
        return 0;
    }

    return 1;
}