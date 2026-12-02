#include <stdio.h>
#include <string.h>

struct Student
{
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
};

int main()
{
    FILE *fp;
    struct Student s, highestStudent;
    char line[200];

    int count = 0;
    float totalMarks = 0;
    float totalAttendance = 0;
    float highestMarks = -1;
    float lowestMarks = 101;

    fp = fopen("students.csv", "r");

    if (fp == NULL)
    {
        printf("Unable to open students.csv\n");
        return 1;
    }

    /* Skip header */
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        printf("CSV file is empty.\n");
        fclose(fp);
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%d,%49[^,],%d,%19[^,],%f,%f",
                   &s.id,
                   s.name,
                   &s.age,
                   s.gender,
                   &s.marks,
                   &s.attendance) == 6)
        {
            count++;
            totalMarks += s.marks;
            totalAttendance += s.attendance;

            if (s.marks > highestMarks)
            {
                highestMarks = s.marks;
                highestStudent = s;
            }

            if (s.marks < lowestMarks)
                lowestMarks = s.marks;
        }
    }

    fclose(fp);

    if (count == 0)
    {
        printf("No valid records found.\n");
        return 0;
    }

    printf("\n----- Dataset Analysis -----\n");

    printf("Number of Records: %d\n", count);
    printf("Average Marks: %.2f\n", totalMarks / count);
    printf("Highest Marks: %.2f\n", highestMarks);
    printf("Lowest Marks: %.2f\n", lowestMarks);
    printf("Average Attendance: %.2f\n",
           totalAttendance / count);

    printf("\nStudent with Highest Marks:\n");
    printf("ID: %d\n", highestStudent.id);
    printf("Name: %s\n", highestStudent.name);
    printf("Age: %d\n", highestStudent.age);
    printf("Gender: %s\n", highestStudent.gender);
    printf("Marks: %.2f\n", highestStudent.marks);
    printf("Attendance: %.2f\n",
           highestStudent.attendance);

    return 0;
}