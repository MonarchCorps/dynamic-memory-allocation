//
// Created by David Okocha on 02/05/2026.
//

#include "dynarray.h"
#include <stdio.h>
#include <stdlib.h>

DynArray* da_create()
{
    // step 1 - allocate the struct itself
    DynArray* da = malloc(sizeof(DynArray));
    if (da == NULL)
    {
        printf("Out of memory\n");
        return NULL;
    }

    // step 2- set fields before using them
    da->capacity = 4;
    da->count = 4;

    // step 3 - allocate the internal data block
    da->data = malloc(da->capacity * sizeof(int));
    if (da->data == NULL)
    {
        printf("Out of memory\n");
        free(da); // already allocated the struct — free it before returning
        return NULL;
    }

    return da;
}


/**
 *
 *The da_push function receives a pointer to a DynArray struct on the heap and a value of int type (an int type is of 4 bytes and a char type is of 1 bytes)
 *Dynamically allocated array lives on the heap but statically allocated array lives on the stack
 *The DynArray struct has three fields, 1. the count, 2. the total capacity which it can contain, 3. a pointer to an int
 *In the da_push function we first check to see if the da->count == da->capacity, if it is then we need to reallocate memory.
 *To reallocate memory we would use realloc, realloc can either shrink or expand memory
 *Next we multiply the capacity by 2
 *After that we use the realloc function to reallocate memory, it accepts two arguments, a memory address to the data it wants to reallocate and a size
 *The size is the capacity multiplied by the size of the data type for that data
 *if for any reason temp is null, we log a message and free the memory.
 *if successful, we then assign that temporary storage to data. Note: don't directly realloc'd into da->data, if it returns NULL, you would lose the pointer -- memory leak.
 *next we assign the value to the data at next index,
 *da->data is the pointer to the heap block of integers.
 *da->data[da->count] is just array indexing — go to the address da->data points to, move forward da->count slots, and write value there.
 *next increment count
 */


// this function receives a pointer to a DynArray struct on the heap
void da_push(DynArray* da, int value)
{
    if (da->count == da->capacity)
    {
        da->capacity *= 2;
        int* temp = realloc(da->data, da->capacity * sizeof(int));

        if (temp == NULL)
        {
            printf("Out of memory\n");
            free(da->data);
            return;
        }
        da->data = temp;
    }

    da->data[da->count] = value;
    da->count++;
};

/**
 *No freeing needed for da_pop. Why? Because shrinking the heap block on every pop would be expensive and unnecessary.
 *The memory stays allocated — you just move the count back.
 *The value at that index becomes invisible to the outside world because nothing can reach beyond da->count.
 */

int da_pop(DynArray* da)
{
    if (da->count == 0)
    {
        printf("There is no element in the array");
        return 0;
    }
    da->count--;
    return da->data[da->count];
}

void da_free(DynArray* da)
{
    free(da->data);
    free(da);
};

int da_get(DynArray* da, int index)
{
    if (index >= da->count)
    {
        printf("Index out of bounds — requested %d, count is %d\n", index, da->count);
        return 0;
    }

    return da->data[index];
}

void da_set(DynArray* da, int index, int value)
{
    if (index >= da->count)
    {
        printf("Index not found, total count of element is %d", da->count);
        return;
    }

    da->data[index] = value;
}

void da_print(const DynArray* da)
{
    for (int i = 0; i < da->count; i++)
    {
        printf("%d\n", da->data[i]);
    }
};
