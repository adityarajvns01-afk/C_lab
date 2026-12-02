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
    int i;

    fp = fopen("students.dat", "wb");

    if (fp == NULL)
    {
        printf("Unable to create file.\n");
        return 1;
    }

    for (i = 0; i < 5; i++)
    {
        printf("\nEnter details of student %d\n", i + 1);

        printf("Roll Number: ");
        scanf("%d", &s.roll);

        printf("Name: ");
        scanf(" %[^\n]", s.name);

        printf("Marks: ");
        scanf("%f", &s.marks);

        if (fwrite(&s, sizeof(struct Student), 1, fp) != 1)
        {
            printf("Error writing record.\n");
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("Unable to open file.\n");
        return 1;
    }

    printf("\nStored Student Records:\n");

    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        printf("\nRoll Number: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f\n", s.marks);
    }

    fclose(fp);

    return 0;
}