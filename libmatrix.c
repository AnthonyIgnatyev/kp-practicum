/*
 * Заменяем чётные по значению элементы матрицы их квадратами.
 */
#include "libmatrix.h"

void processMatrix(int mat[][MAT_COLS], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            if (mat[i][j] % 2 == 0)
                mat[i][j] = mat[i][j] * mat[i][j];
}
