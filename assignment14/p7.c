#include <stdio.h>
#include <stdlib.h>

int *createArray(int n)
{
    int *arr, i;

    arr = (int *)malloc(n * sizeof(int));

    if (arr == NULL)
        return NULL;

    printf("Enter %d elements:\n", n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    return arr;
}

int main()
{
    int *arr, n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n <= 0)
        return 1;

    arr = createArray(n);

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

    return 0;
}