#include <stdio.h>

struct Employee
{
    int id;
    char name[50];
    char department[50];
    float salary;
};

int main()
{
    FILE *fp;
    struct Employee e;
    int n, i;

    fp = fopen("employees.dat", "ab");

    if (fp == NULL)
    {
        printf("Unable to open file.\n");
        return 1;
    }

    printf("How many employees do you want to add? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEmployee %d\n", i + 1);

        printf("Employee ID: ");
        scanf("%d", &e.id);

        printf("Name: ");
        scanf(" %[^\n]", e.name);

        printf("Department: ");
        scanf(" %[^\n]", e.department);

        printf("Salary: ");
        scanf("%f", &e.salary);

        if (fwrite(&e, sizeof(struct Employee), 1, fp) != 1)
        {
            printf("Error writing record.\n");
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    fp = fopen("employees.dat", "rb");

    if (fp == NULL)
    {
        printf("Unable to open file.\n");
        return 1;
    }

    printf("\nAll Employee Records:\n");

    while (fread(&e, sizeof(struct Employee), 1, fp) == 1)
    {
        printf("\nID: %d", e.id);
        printf("\nName: %s", e.name);
        printf("\nDepartment: %s", e.department);
        printf("\nSalary: %.2f\n", e.salary);
    }

    fclose(fp);

    return 0;
}