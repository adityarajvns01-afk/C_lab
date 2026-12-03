#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *arr, *newArr, i;

    arr = (int *)calloc(3, sizeof(int));

    if (arr == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    printf("Enter 3 elements:\n");

    for (i = 0; i < 3; i++)
    {
        scanf("%d", &arr[i]);
    }

    newArr = (int *)calloc(5, sizeof(int));

    if (newArr == NULL)
    {
        free(arr);
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < 3; i++)
    {
        newArr[i] = arr[i];
    }

    printf("Enter 2 additional elements:\n");

    for (i = 3; i < 5; i++)
    {
        scanf("%d", &newArr[i]);
    }

    printf("Expanded array:\n");

    for (i = 0; i < 5; i++)
    {
        printf("%d ", newArr[i]);
    }

    free(arr);
    free(newArr);

    return 0;
}