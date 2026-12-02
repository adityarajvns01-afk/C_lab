#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp;
    char line[500];
    char longest[500] = "";
    int lineNumber = 0;
    int longestLineNumber = 0;
    size_t maxLength = 0;

    fp = fopen("story.txt", "r");

    if (fp == NULL)
    {
        printf("Unable to open story.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        lineNumber++;

        printf("%d: %s", lineNumber, line);

        if (strlen(line) > maxLength)
        {
            maxLength = strlen(line);
            strcpy(longest, line);
            longestLineNumber = lineNumber;
        }
    }

    fclose(fp);

    printf("\n\nLongest line is line %d:\n", longestLineNumber);
    printf("%s", longest);

    return 0;
}