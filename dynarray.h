//
// Created by David Okocha on 02/05/2026.
//

#ifndef DYNAMIC_ARRAY_DYNARRAY_H
#define DYNAMIC_ARRAY_DYNARRAY_H

typedef struct
{
    int* data; // pointer to heap block holding the elements
    int count; // how many elements currently stored
    int capacity; // how many elements the allocation can hold
} DynArray;

DynArray* da_create();
void da_push(DynArray* da, int value);
int da_pop(DynArray* da);
int da_get(DynArray* da, int index);
void da_set(DynArray* da, int index, int value);
void da_free(DynArray* da);
void da_print(const DynArray* da);

#endif //DYNAMIC_ARRAY_DYNARRAY_H
