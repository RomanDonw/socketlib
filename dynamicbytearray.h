#pragma once

#include <stddef.h>
#include <stdbool.h>

struct
{
    char *data;
    size_t size;
} typedef DBYTEARRAY;

DBYTEARRAY *dbytearray_new(size_t size);
DBYTEARRAY *dbytearray_fromstr(const char *str);
void dbytearray_delete(DBYTEARRAY *array);
void dbytearray_resize(DBYTEARRAY *array, size_t size);
DBYTEARRAY *dbytearray_clone(const DBYTEARRAY *array);
void dbytearray_move(DBYTEARRAY *array, size_t from_index, size_t to_index, size_t length);
void dbytearray_copy(DBYTEARRAY *dest, const DBYTEARRAY *src, size_t from_index, size_t to_index, size_t length);
void dbytearray_insert(DBYTEARRAY *dest, const DBYTEARRAY *src, size_t start_index);
void dbytearray_remove(DBYTEARRAY *array, size_t start_index, size_t length);
DBYTEARRAY *dbytearray_select(const DBYTEARRAY *array, size_t start_index, size_t length);
DBYTEARRAY *dbytearray_cut(DBYTEARRAY *array, size_t start_index, size_t length);
void dbytearray_pushback(DBYTEARRAY *dest, const DBYTEARRAY *src);
DBYTEARRAY *dbytearray_popback(DBYTEARRAY *array, size_t length);
void dbytearray_print(const DBYTEARRAY *array);
bool dbytearray_findfirst(size_t *out_index, const DBYTEARRAY *array, char symbol, size_t start_index);
bool dbytearray_compare(const DBYTEARRAY *array1, const DBYTEARRAY *array2);
void dbytearray_printasstring(const DBYTEARRAY *array);