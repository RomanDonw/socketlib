#include "dynamicbytearray.h"

#include <stdlib.h>
#include <string.h>

DBYTEARRAY *dbytearray_new(size_t size)
{
    DBYTEARRAY *ret = malloc(sizeof(DBYTEARRAY));
    ret->size = size;
    ret->data = malloc(size);
    return ret;
}

/*DBYTEARRAY *dbytearray_new()
{
    DBYTEARRAY *ret = malloc(sizeof(DBYTEARRAY));
    ret->size = 0;
    ret->data = NULL;
    return ret;
}*/

void dbytearray_delete(DBYTEARRAY *array)
{
    if (array->data && array->size > 0) free(array->data);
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

void dbytearray_insert(DBYTEARRAY *dest, const DBYTEARRAY *src, size_t start_index)
{
    //if (start_index >)
    dest->size += src->size;
    dest->data = realloc(dest->data, dest->size + src->size);
    memcpy(dest->data + start_index + src->size, dest->data + start_index, dest->size - start_index);
    memcpy(dest->data + start_index, src->data, src->size);
}

void dbytearray_pushback(DBYTEARRAY *dest, const DBYTEARRAY *src);
void dbytearray_copystr(DBYTEARRAY *array, const char *str);