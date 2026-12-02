#include <stdio.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

int main()
{
    FILE *fp;
    struct Student s;
    int roll;
    int found = 0;
    float newMarks;

    fp = fopen("students.dat", "rb+");

    if (fp == NULL)
    {
        printf("Unable to open students.dat\n");
        return 1;
    }

    printf("Enter roll number to update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            printf("Student: %s\n", s.name);
            printf("Current Marks: %.2f\n", s.marks);

            printf("Enter new marks: ");
            scanf("%f", &newMarks);

            s.marks = newMarks;

            if (fseek(fp, -(long)sizeof(struct Student), SEEK_CUR) != 0)
            {
                printf("Error locating record.\n");
                fclose(fp);
                return 1;
            }

            if (fwrite(&s, sizeof(struct Student), 1, fp) != 1)
            {
                printf("Error updating record.\n");
                fclose(fp);
                return 1;
            }

            found = 1;
            printf("Record updated successfully.\n");
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");

    fclose(fp);

    return 0;
}