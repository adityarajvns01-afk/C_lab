#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *ptr;

    ptr = (int *)malloc(sizeof(int));

    if (ptr == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    printf("Enter an integer: ");
    scanf("%d", ptr);

    printf("Value = %d", *ptr);

    free(ptr);
    ptr = NULL;

    return 0;
}