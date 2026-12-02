#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 8
#define N 7

static long comparisons;
static long shifts;
static long assignments;

static void print_matrix(int a[M][N])
{
    int i, j;
    for (i = 0; i < M; i++)
    {
        for (j = 0; j < N; j++)
        {
            printf(" %4d", a[i][j]);
        }
        printf("\n");
    }
}

static void sort_column(int a[M][N], int col)
{
    int i, k, key, left, right, mid;

    for (i = 1; i < M; i++)
    {
        key = a[i][col];
        assignments++;
        left = 0;
        right = i;
        while (left < right)
        {
            mid = (left + right) / 2;
            comparisons++;
            if (a[mid][col] <= key)
            {
                left = mid + 1;
            }
            else
            {
                right = mid;
            }
        }
        for (k = i; k > left; k--)
        {
            a[k][col] = a[k - 1][col];
            shifts++;
            assignments++;
        }
        a[left][col] = key;
        assignments++;
    }
}

int main(void)
{
    int a[M][N];
    int i, j, choice;

    printf("1 - columns already sorted\n");
    printf("2 - random numbers\n");
    printf("3 - columns sorted in reverse order\n");
    printf("Choice: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 3)
    {
        printf("Invalid choice\n");
        return 1;
    }

    srand((unsigned) time(NULL));
    for (i = 0; i < M; i++)
    {
        for (j = 0; j < N; j++)
        {
            if (choice == 1)
            {
                a[i][j] = (i + 1) * 10 + j;
            }
            else if (choice == 2)
            {
                a[i][j] = rand() % 90 + 10;
            }
            else
            {
                a[i][j] = (M - i) * 10 + j;
            }
        }
    }

    printf("\nInitial matrix:\n");
    print_matrix(a);

    for (j = 0; j < N; j++)
    {
        sort_column(a, j);
    }

    printf("\nSorted matrix (each column in non-decreasing order):\n");
    print_matrix(a);
    printf("\nComparisons (C): %ld\n", comparisons);
    printf("Shifts: %ld\n", shifts);
    printf("Assignments (R): %ld\n", assignments);

    return 0;
}