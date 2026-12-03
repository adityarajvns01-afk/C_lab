#include <stdio.h>
#include <stdlib.h>

void createArray(int **arr, int n)
{
    int i;

    *arr = (int *)malloc(n * sizeof(int));

    if (*arr == NULL)
        return;

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &(*arr)[i]);
    }
}

int main()
{
    int *arr = NULL;
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n <= 0)
        return 1;

    createArray(&arr, n);

    if (arr == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    printf("Array elements are:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}