#include <stdio.h>

int main()
{
    FILE *source, *destination;
    int ch;
    int count = 0;

    source = fopen("source.txt", "r");

    if (source == NULL)
    {
        printf("Unable to open source.txt\n");
        return 1;
    }

    destination = fopen("destination.txt", "w");

    if (destination == NULL)
    {
        printf("Unable to create destination.txt\n");
        fclose(source);
        return 1;
    }

    while ((ch = fgetc(source)) != EOF)
    {
        if (fputc(ch, destination) == EOF)
        {
            printf("Error writing to destination file.\n");
            fclose(source);
            fclose(destination);
            return 1;
        }
        count++;
    }

    fclose(source);
    fclose(destination);

    printf("File copied successfully.\n");
    printf("Total characters copied = %d\n", count);

    return 0;
}