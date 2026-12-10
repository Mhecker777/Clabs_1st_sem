#ifndef FILE_IO_H
#define FILE_IO_H

#include "deque.h"

int file_write_deque(const char *filename, const Deque *dq, const char *mode);
int file_load_deques(const char *filename, Deque *original, Deque *sorted);

#endif