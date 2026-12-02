#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

struct Student
{
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
    int marksMissing;
};

int main()
{
    FILE *fp, *out;
    struct Student students[MAX];

    char line[300];
    char marksText[30];

    int count = 0;
    int originalCount = 0;
    int duplicateCount = 0;
    int invalidCount = 0;
    int correctedCount = 0;
    int finalCount = 0;

    int i, j;
    int duplicate;

    float totalMarks = 0;
    int validMarksCount = 0;
    float averageMarks;

    fp = fopen("students.csv", "r");

    if (fp == NULL)
    {
        printf("Unable to open students.csv\n");
        return 1;
    }

    /* Skip CSV header */
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        printf("File is empty.\n");
        fclose(fp);
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        struct Student s;

        /* Remove blank lines */
        if (line[0] == '\n' || line[0] == '\r')
            continue;

        originalCount++;

        marksText[0] = '\0';

        if (sscanf(line,
                   "%d,%49[^,],%d,%19[^,],%29[^,],%f",
                   &s.id,
                   s.name,
                   &s.age,
                   s.gender,
                   marksText,
                   &s.attendance) < 5)
        {
            invalidCount++;
            continue;
        }

        /* Detect missing marks */
        if (strlen(marksText) == 0)
        {
            s.marksMissing = 1;
            s.marks = 0;
        }
        else
        {
            s.marksMissing = 0;
            s.marks = atof(marksText);
        }

        /* Check duplicate ID */
        duplicate = 0;

        for (i = 0; i < count; i++)
        {
            if (students[i].id == s.id)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            duplicateCount++;
            continue;
        }

        /* Check invalid attendance */
        if (s.attendance < 0 || s.attendance > 100)
        {
            invalidCount++;
            continue;
        }

        /* Check invalid marks */
        if (!s.marksMissing &&
            (s.marks < 0 || s.marks > 100))
        {
            invalidCount++;
            continue;
        }

        students[count] = s;

        if (!s.marksMissing)
        {
            totalMarks += s.marks;
            validMarksCount++;
        }

        count++;
    }

    fclose(fp);

    if (validMarksCount > 0)
        averageMarks = totalMarks / validMarksCount;
    else
        averageMarks = 0;

    /* Replace missing marks with average */
    for (i = 0; i < count; i++)
    {
        if (students[i].marksMissing)
        {
            students[i].marks = averageMarks;
            students[i].marksMissing = 0;
            correctedCount++;
        }
    }

    out = fopen("cleaned_students.csv", "w");

    if (out == NULL)
    {
        printf("Unable to create cleaned_students.csv\n");
        return 1;
    }

    fprintf(out,
            "ID,Name,Age,Gender,Marks,Attendance\n");

    for (i = 0; i < count; i++)
    {
        if (fprintf(out, "%d,%s,%d,%s,%.2f,%.2f\n",
                    students[i].id,
                    students[i].name,
                    students[i].age,
                    students[i].gender,
                    students[i].marks,
                    students[i].attendance) < 0)
        {
            printf("Error writing cleaned data.\n");
            fclose(out);
            return 1;
        }

        finalCount++;
    }

    fclose(out);

    printf("\n----- Preprocessing Report -----\n");

    printf("Original Records : %d\n",
           originalCount);

    printf("Duplicate Records: %d\n",
           duplicateCount);

    printf("Invalid Records  : %d\n",
           invalidCount);

    printf("Corrected Records: %d\n",
           correctedCount);

    printf("Final Records    : %d\n",
           finalCount);

    printf("Average Marks used for missing values: %.2f\n",
           averageMarks);

    printf("\nCleaned data saved in cleaned_students.csv\n");

    return 0;
}