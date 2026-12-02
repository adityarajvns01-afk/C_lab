#include <stdio.h>
#include <ctype.h>

int main()
{
    FILE *fp;
    char filename[100];
    int ch;
    int characters = 0, words = 0, lines = 0;
    int digits = 0, alphabets = 0;
    int spaces = 0, special = 0;
    int inWord = 0;
    int lastChar = '\n';

    printf("Enter file name: ");
    scanf("%99s", filename);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Unable to open file.\n");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF)
    {
        characters++;
        lastChar = ch;

        if (isalpha((unsigned char)ch))
            alphabets++;
        else if (isdigit((unsigned char)ch))
            digits++;
        else if (ch == ' ')
            spaces++;
        else if (ch != '\n' && ch != '\t')
            special++;

        if (ch == '\n')
            lines++;

        if (isspace((unsigned char)ch))
            inWord = 0;
        else if (!inWord)
        {
            words++;
            inWord = 1;
        }
    }

    if (characters > 0 && lastChar != '\n')
        lines++;

    fclose(fp);

    printf("\nFile Statistics\n");
    printf("Characters = %d\n", characters);
    printf("Words = %d\n", words);
    printf("Lines = %d\n", lines);
    printf("Digits = %d\n", digits);
    printf("Alphabets = %d\n", alphabets);
    printf("Spaces = %d\n", spaces);
    printf("Special Characters = %d\n", special);

    return 0;
}