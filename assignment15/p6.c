#include <stdio.h>
#include <string.h>

int main()
{
    FILE *input, *output;
    char line[1000];
    char oldWord[100], newWord[100];
    char *pos;
    int oldLen;

    printf("Enter word to search: ");
    scanf("%99s", oldWord);

    printf("Enter replacement word: ");
    scanf("%99s", newWord);

    input = fopen("input.txt", "r");

    if (input == NULL)
    {
        printf("Unable to open input.txt\n");
        return 1;
    }

    output = fopen("output.txt", "w");

    if (output == NULL)
    {
        printf("Unable to create output.txt\n");
        fclose(input);
        return 1;
    }

    oldLen = strlen(oldWord);

    while (fgets(line, sizeof(line), input) != NULL)
    {
        char *current = line;

        while ((pos = strstr(current, oldWord)) != NULL)
        {
            while (current < pos)
            {
                fputc(*current, output);
                current++;
            }

            fprintf(output, "%s", newWord);
            current += oldLen;
        }

        fprintf(output, "%s", current);
    }

    fclose(input);
    fclose(output);

    printf("Search and replace completed.\n");
    printf("Modified data stored in output.txt\n");

    return 0;
}