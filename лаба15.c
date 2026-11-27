#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX 20

void fill_2d(int arr[7][7]);
void print_2d(int arr[7][7]);
void transpose_2d(int src[7][7], int dst[7][7]);
int sum_col2_gt10(int arr[7][7]);
int count_row_pairs(int arr[7][7]);
void find_lowest_max(int arr[7][7], int* max_r, int* max_c);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");
    srand((unsigned int)time(NULL));

    printf("--- задание 1 ---\n");
    int A[MAX][MAX];
    int rows, cols, i, j;

    printf("Введите количество строк и столбцов (от 1 до 20): ");
    scanf("%d %d", &rows, &cols);

    if (rows <= 0 || rows > MAX || cols <= 0 || cols > MAX)
    {
        printf("ошибка: неекорректный размер массива!\n");
        return 0;
    }

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            A[i][j] = i + j;
        }
    }

    printf("\n    ");
    for (j = 0; j < cols; j++) printf("%4d", j);
    printf("\n");
    for (i = 0; i < rows; i++)
    {
        printf("%2d |", i);
        for (j = 0; j < cols; j++)
        {
            printf("%4d", A[i][j]);
        }
        printf("\n");
    }

    printf("Элемент в правом вехнем углу: %d\n", A[0][cols - 1]);

    int r_search;
    printf("Введите номер строки для поиска минимума (0..%d): ", rows - 1);
    scanf("%d", &r_search);
    if (r_search >= 0 && r_search < rows)
    {
        int min_val = A[r_search][0];
        for (j = 1; j < cols; j++)
        {
            if (A[r_search][j] < min_val) min_val = A[r_search][j];
        }
        printf("минимальный элемент в строке %d: %d\n", r_search, min_val);
    }

    int c_search;
    printf("введите номер столбца для поиска максимума (0..%d): ", cols - 1);
    scanf("%d", &c_search);
    if (c_search >= 0 && c_search < cols)
    {
        int max_val = A[0][c_search];
        for (i = 1; i < rows; i++)
        {
            if (A[i][c_search] > max_val) max_val = A[i][c_search];
        }
        printf("Максимальный элемент в столбце %d: %d\n", c_search, max_val);
    }

    int diag_target, found_diag = 0;
    int diag_len = (rows < cols) ? rows : cols;
    printf("Введите число для поиска на главной диагонали: ");
    scanf("%d", &diag_target);
    for (i = 0; i < diag_len; i++)
    {
        if (A[i][i] == diag_target)
        {
            printf("Найдено на позиции [%d][%d]\n", i, i);
            found_diag = 1;
        }
    }
    if (!found_diag) printf("Значение на диагонали не найдено.\n");

    printf("\n=== ЗАДАНИЕ 2 ===\n");
    int B[7][7], BT[7][7];
    fill_2d(B);
    printf("Исходный массив 7x7:\n");
    print_2d(B);

    transpose_2d(B, BT);
    printf("\nТранспонированный массив 7x7:\n");
    print_2d(BT);

    printf("Сумма элементов 2-го столбца > 10: %d\n", sum_col2_gt10(B));
    printf("Число пар одинаковых соседей в строках: %d\n", count_row_pairs(B));

    int mr, mc;
    find_lowest_max(B, &mr, &mc);
    printf("Координаты самого нижнего максимума (%d): строка %d, столбец %d\n", B[mr][mc], mr, mc);

    printf("\n=== ЗАДАНИЕ 3 (Вариант 9) ===\n");
    int students[10][5];
    int sum_5course = 0;

    printf("Количество студентов (10 групп x 5 курсов):\n");
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 5; j++)
        {
            students[i][j] = 15 + rand() % 16;
            printf("%4d", students[i][j]);
        }
        sum_5course += students[i][4];
        printf("\n");
    }
    printf("Общее число студентов на 5-м курсе: %d\n", sum_5course);

    return 0;
}

void fill_2d(int arr[7][7])
{
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            arr[i][j] = -10 + rand() % 21;
        }
    }
}

void print_2d(int arr[7][7])
{
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            printf("%4d", arr[i][j]);
        }
        printf("\n");
    }
}

void transpose_2d(int src[7][7], int dst[7][7])
{
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            dst[j][i] = src[i][j];
        }
    }
}

int sum_col2_gt10(int arr[7][7])
{
    int sum = 0;
    for (int i = 0; i < 7; i++)
    {
        if (arr[i][1] > 10) sum += arr[i][1];
    }
    return sum;
}

int count_row_pairs(int arr[7][7])
{
    int pairs = 0;
    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (arr[i][j] == arr[i][j + 1]) pairs++;
        }
    }
    return pairs;
}

void find_lowest_max(int arr[7][7], int* max_r, int* max_c)
{
    int max_v = arr[0][0];
    *max_r = 0;
    *max_c = 0;
    for (int j = 0; j < 7; j++)
    {
        for (int i = 0; i < 7; i++)
        {
            if (arr[i][j] >= max_v)
            {
                max_v = arr[i][j];
                *max_r = i;
                *max_c = j;
            }
        }
    }
}
