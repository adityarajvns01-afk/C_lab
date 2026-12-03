#include <stdio.h>
#include <stdlib.h>

int main()
{
    int **arr;
    int r, c, i, j;

    printf("Enter number of rows: ");
    scanf("%d", &r);

    printf("Enter number of columns: ");
    scanf("%d", &c);

    if (r <= 0 || c <= 0)
        return 1;

    arr = (int **)malloc(r * sizeof(int *));

    if (arr == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < r; i++)
    {
        arr[i] = (int *)malloc(c * sizeof(int));

        if (arr[i] == NULL)
        {
            for (j = 0; j < i; j++)
                free(arr[j]);

            free(arr);
            printf("Memory allocation failed");
            return 1;
        }
    }

    printf("Enter matrix elements:\n");

    for (i = 0; i < r; i++)
    {
        for (j = 0; j < c; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }

    printf("Matrix is:\n");

    for (i = 0; i < r; i++)
    {
        for (j = 0; j < c; j++)
        {
            printf("%d ", arr[i][j]);
        }

        printf("\n");
    }

    for (i = 0; i < r; i++)
    {
        free(arr[i]);
    }

    free(arr);

    return 0;
}