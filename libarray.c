/*
 * Заменяем чётные по значению элементы массива их квадратами.
 */
#include "libarray.h"

void processArray(int *arr, int size)
{
    int i;
    for (i = 0; i < size; i++)
        if (arr[i] % 2 == 0)
            arr[i] = arr[i] * arr[i];
}
