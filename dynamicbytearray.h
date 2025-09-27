#pragma once

#include <stddef.h>

struct
{
    char *data;
    size_t size;
} typedef DBYTEARRAY;

DBYTEARRAY *dbytearray_new(size_t size);
//DBYTEARRAY *dbytearray_new();
void dbytearray_delete(DBYTEARRAY *array);
void dbytearray_resize(DBYTEARRAY *array, size_t size);
DBYTEARRAY *dbytearray_clone(const DBYTEARRAY *array);
void dbytearray_insert(DBYTEARRAY *dest, const DBYTEARRAY *src, size_t start_index);
void dbytearray_pushback(DBYTEARRAY *dest, const DBYTEARRAY *src);
void dbytearray_copystr(DBYTEARRAY *array, const char *str);