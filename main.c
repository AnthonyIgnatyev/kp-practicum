/*
 * Программа с меню: загружает нужную динамическую библиотеку
 * и обрабатывает массив или матрицу.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
typedef HMODULE LibHandle;
#define LIB_ARRAY "libarray.dll"
#define LIB_MATRIX "libmatrix.dll"
#else
#include <dlfcn.h>
typedef void *LibHandle;
#define LIB_ARRAY "./libarray.so"
#define LIB_MATRIX "./libmatrix.so"
#endif

typedef void (*ArrayFunc)(int *, int);
typedef void (*MatrixFunc)(int[][6], int, int);

#define ARRAY_SIZE 20
#define ROWS 5
#define COLS 6

static void fillArray(int *arr, int size)
{
    int i;
    for (i = 0; i < size; i++)
        arr[i] = rand() % 101 - 50;
}

static void printArray(const int *arr, int size)
{
    int i;
    for (i = 0; i < size; i++)
        printf("%6d", arr[i]);
    printf("\n");
}

static void fillMatrix(int mat[][COLS], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            mat[i][j] = rand() % 101 - 50;
}

static void printMatrix(int mat[][COLS], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
            printf("%6d", mat[i][j]);
        printf("\n");
    }
}

static LibHandle loadLibrary(const char *name)
{
#ifdef _WIN32
    return LoadLibraryA(name);
#else
    return dlopen(name, RTLD_LAZY);
#endif
}

static void *getFunction(LibHandle lib, const char *name)
{
#ifdef _WIN32
    return (void *)GetProcAddress(lib, name);
#else
    return dlsym(lib, name);
#endif
}

static void closeLibrary(LibHandle lib)
{
#ifdef _WIN32
    FreeLibrary(lib);
#else
    dlclose(lib);
#endif
}

int main(void)
{
    int choice;

    srand((unsigned)time(NULL));

    printf("Динамические библиотеки. Вариант 10.\n");
    printf("Чётные элементы массива A(%d) и матрицы B(%dx%d)\n",
           ARRAY_SIZE, ROWS, COLS);
    printf("заменяются их квадратами.\n\n");

    do
    {
        printf("Меню:\n");
        printf("  1 - работа с массивом A(%d)\n", ARRAY_SIZE);
        printf("  2 - работа с матрицей B(%dx%d)\n", ROWS, COLS);
        printf("  0 - выход\n");
        printf("Введите пункт меню: ");
        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 1)
        {
            int arr[ARRAY_SIZE];
            LibHandle lib = loadLibrary(LIB_ARRAY);
            ArrayFunc process;
            if (lib == NULL)
            {
                printf("Не удалось загрузить %s\n", LIB_ARRAY);
                continue;
            }
            process = (ArrayFunc)getFunction(lib, "processArray");
            if (process == NULL)
            {
                printf("В библиотеке нет функции processArray\n");
                closeLibrary(lib);
                continue;
            }
            fillArray(arr, ARRAY_SIZE);
            printf("Исходный массив:\n");
            printArray(arr, ARRAY_SIZE);
            process(arr, ARRAY_SIZE);
            printf("После обработки:\n");
            printArray(arr, ARRAY_SIZE);
            closeLibrary(lib);
        }
        else if (choice == 2)
        {
            int mat[ROWS][COLS];
            LibHandle lib = loadLibrary(LIB_MATRIX);
            MatrixFunc process;
            if (lib == NULL)
            {
                printf("Не удалось загрузить %s\n", LIB_MATRIX);
                continue;
            }
            process = (MatrixFunc)getFunction(lib, "processMatrix");
            if (process == NULL)
            {
                printf("В библиотеке нет функции processMatrix\n");
                closeLibrary(lib);
                continue;
            }
            fillMatrix(mat, ROWS, COLS);
            printf("Исходная матрица:\n");
            printMatrix(mat, ROWS, COLS);
            process(mat, ROWS, COLS);
            printf("После обработки:\n");
            printMatrix(mat, ROWS, COLS);
            closeLibrary(lib);
        }
        printf("\n");
    } while (choice != 0);

    return 0;
}
