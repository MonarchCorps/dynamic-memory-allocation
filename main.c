#include <stdio.h>
#include <stdlib.h>

#include "dynarray.h"

int main(void)
{
    DynArray* da = da_create();
    da_push(da, 10);
    da_push(da, 9);

    da_pop(da);

    da_print(da);

    return 0;
}
