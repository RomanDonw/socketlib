#include "dynamicbytearray.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

DBYTEARRAY *dbytearray_new(size_t size)
{
    DBYTEARRAY *ret = malloc(sizeof(DBYTEARRAY));
    ret->size = size;
    ret->data = malloc(size);
    return ret;
}

DBYTEARRAY *dbytearray_fromstr(const char *str)
{
    size_t strsize = strlen(str);
    DBYTEARRAY *ret = dbytearray_new(strsize);
    memcpy(ret->data, str, strsize);
    return ret;
}

void dbytearray_delete(DBYTEARRAY *array)
{
    free(array->data);
    free(array);
}

void dbytearray_resize(DBYTEARRAY *array, size_t size)
{
    array->size = size;
    array->data = realloc(array->data, size);
}

DBYTEARRAY *dbytearray_clone(const DBYTEARRAY *array)
{
    DBYTEARRAY *ret = dbytearray_new(array->size);
    memcpy(ret->data, array->data, array->size);
    return ret;
}

inline void dbytearray_move(DBYTEARRAY *array, size_t from_index, size_t to_index, size_t length)
{
    memmove(array->data + to_index, array->data + from_index, length);
}

inline void dbytearray_copy(DBYTEARRAY *dest, const DBYTEARRAY *src, size_t from_index, size_t to_index, size_t length)
{
    memcpy(dest->data + to_index, src->data + from_index, length);
}

void dbytearray_insert(DBYTEARRAY *dest, const DBYTEARRAY *src, size_t start_index)
{
    dest->size += src->size;
    dest->data = realloc(dest->data, dest->size + src->size);
    //memcpy(dest->data + start_index + src->size, dest->data + start_index, dest->size - start_index);
    dbytearray_move(dest, start_index, start_index + src->size, dest->size - start_index);
    //memcpy(dest->data + start_index, src->data, src->size);
    dbytearray_copy(dest, src, 0, start_index, src->size);
}

void dbytearray_remove(DBYTEARRAY *array, size_t start_index, size_t length)
{
    array->size -= length;
    dbytearray_move(array, start_index + length, array->size - 1, array->size - (start_index + length));
    array->data = realloc(array->data, array->size);
}

DBYTEARRAY *dbytearray_select(const DBYTEARRAY *array, size_t start_index, size_t length)
{
    DBYTEARRAY *ret = dbytearray_new(length);
    dbytearray_copy(ret, array, start_index, 0, length);
    return ret;
}

DBYTEARRAY *dbytearray_cut(DBYTEARRAY *array, size_t start_index, size_t length)
{
    DBYTEARRAY *ret = dbytearray_new(length);
    dbytearray_copy(ret, array, start_index, 0, length);
    dbytearray_remove(array, start_index, length);
    return ret;
}

void dbytearray_pushback(DBYTEARRAY *dest, const DBYTEARRAY *src)
{
    dest->data = realloc(dest->data, dest->size + src->size);
    dbytearray_copy(dest, src, 0, dest->size, src->size);
    dest->size += src->size;
}

DBYTEARRAY *dbytearray_popback(DBYTEARRAY *array, size_t length)
{
    DBYTEARRAY *ret = dbytearray_new(array->size - length);
    dbytearray_copy(ret, array, array->size - length, 0, length);
    dbytearray_remove(array, array->size - length, length);
    return ret;
}

void dbytearray_print(const DBYTEARRAY *array)
{
    for (size_t i = 0; i < array->size; i++) printf("%i\t", *(array->data + i));
    printf("\n");
}

bool dbytearray_findfirst(size_t *out_index, const DBYTEARRAY *array, char symbol, size_t start_index)
{
    for (size_t i = start_index; i < array->size; i++) if (*(array->data + i) == symbol) { *(out_index) = i; return true; };
    return false;
}

bool dbytearray_compare(const DBYTEARRAY *array1, const DBYTEARRAY *array2)
{
    if (array1->size != array2->size) return false;
    for (size_t i = 0; i < array1->size; i++) if (*(array1->data + i) != *(array2->data + i)) return false;
    return true;
}

void dbytearray_printasstring(const DBYTEARRAY *array)
{
    for (size_t i = 0; i < array->size; i++) printf("%c", *(array->data + i));
    printf("\n");
}