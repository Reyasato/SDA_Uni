#include <stdio.h>

#define MAX_N 10

static int binary_search_diagonal(double a[MAX_N][MAX_N], int n, double x, int *steps)
{
    int left = 0;
    int right = n - 1;
    int mid;

    *steps = 0;
    while (left <= right)
    {
        mid = (left + right) / 2;
        (*steps)++;
        if (a[mid][mid] == x)
        {
            return mid;
        }
        else if (a[mid][mid] < x)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
    return -1;
}

int main(void)
{
    double a[MAX_N][MAX_N];
    double x;
    int n, i, j, index, steps;

    printf("Enter matrix size n (1..%d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N)
    {
        printf("Invalid size\n");
        return 1;
    }

    printf("Enter the matrix row by row (%d numbers per row).\n", n);
    printf("Elements of the main diagonal must be in non-decreasing order.\n");
    for (i = 0; i < n; i++)
    {
        printf("Row %d: ", i + 1);
        for (j = 0; j < n; j++)
        {
            if (scanf("%lf", &a[i][j]) != 1)
            {
                printf("Invalid number\n");
                return 1;
            }
        }
    }

    printf("\nThe matrix:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%8.2f", a[i][j]);
        }
        printf("\n");
    }

    while (1)
    {
        printf("\nEnter X to search (any non-number to stop): ");
        if (scanf("%lf", &x) != 1)
        {
            break;
        }
        index = binary_search_diagonal(a, n, x, &steps);
        if (index >= 0)
        {
            printf("Found: row %d, column %d (indices [%d][%d])\n",
                   index + 1, index + 1, index, index);
        }
        else
        {
            printf("Number %.2f is not in the main diagonal\n", x);
        }
        printf("Steps of binary search: %d\n", steps);
    }

    return 0;
}