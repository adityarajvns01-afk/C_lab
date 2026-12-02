#include <stdio.h>

int main()
{
    FILE *fp;
    int num;
    int position;
    int i;
    long location;

    fp = fopen("numbers.dat", "wb");

    if (fp == NULL)
    {
        printf("Unable to create file.\n");
        return 1;
    }

    printf("Enter 10 integers:\n");

    for (i = 0; i < 10; i++)
    {
        printf("Integer %d: ", i + 1);
        scanf("%d", &num);

        if (fwrite(&num, sizeof(int), 1, fp) != 1)
        {
            printf("Error writing to file.\n");
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    fp = fopen("numbers.dat", "rb");

    if (fp == NULL)
    {
        printf("Unable to open file.\n");
        return 1;
    }

    printf("\nEnter record position (1-10): ");
    scanf("%d", &position);

    if (position < 1 || position > 10)
    {
        printf("Invalid position.\n");
        fclose(fp);
        return 1;
    }

    if (fseek(fp, (position - 1) * sizeof(int), SEEK_SET) != 0)
    {
        printf("fseek failed.\n");
        fclose(fp);
        return 1;
    }

    location = ftell(fp);
    printf("Current byte position = %ld\n", location);

    if (fread(&num, sizeof(int), 1, fp) != 1)
    {
        printf("Error reading record.\n");
        fclose(fp);
        return 1;
    }

    printf("Integer at position %d = %d\n", position, num);

    rewind(fp);

    printf("Position after rewind = %ld\n", ftell(fp));

    fclose(fp);

    return 0;
}