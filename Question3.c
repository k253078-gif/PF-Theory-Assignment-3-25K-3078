#include <stdio.h>
#include <string.h>
typedef struct 
{
    int id;
    char name[50];
    char designation[50];
    float salary;
} Employee;

void displayEmployees(Employee emp[], int n)
{
    printf("ID\tName\t\tDesignation\t\tSalary\n");
    int i;
    for (i = 0; i < n; i++)
    {
        printf("%d\t%-15s %-15s %.2f\n",
               emp[i].id,
               emp[i].name,
               emp[i].designation,
               emp[i].salary);
    }
}

void findHighestSalary(Employee emp[], int n)
{
    float maxSalary = emp[0].salary;
	int i;
    for ( i = 1; i < n; i++)
    {
        if (emp[i].salary > maxSalary)
            maxSalary = emp[i].salary;
    }

    printf("\nEmployees with Highest Salary (%.2f):\n", maxSalary);

    for ( i = 0; i < n; i++)
    {
        if (emp[i].salary == maxSalary)
        {
            printf("\nID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                   emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
        }
    }
}

void searchEmployee(Employee emp[], int n)
{
    int choice;
    printf("\nSearch By:\n1. ID\n2. Name\nEnter option: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1)
    {
        int id;
        printf("Enter Employee ID: ");
        scanf("%d", &id);
		int i;
        for ( i = 0; i < n; i++)
        {
            if (emp[i].id == id)
            {
                printf("\nEmployee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                return;
            }
        }
        printf("\nEmployee Not Found!\n");
    }
    else if (choice == 2)
    {
        char name[50];
        printf("Enter Employee Name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
		int i;
        for (i = 0; i < n; i++)
        {
            if (strcmp(emp[i].name, name) == 0)
            {
                printf("\nEmployee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                return;
            }
        }
        printf("\nEmployee Not Found!\n");
    }
    else
    {
        printf("\nInvalid Choice.\n");
    }
}

void giveBonus(Employee emp[], int n, float threshold)
{
		int i;
    for ( i = 0; i < n; i++)
    {
        if (emp[i].salary < threshold)
        {
            emp[i].salary = emp[i].salary + (emp[i].salary * 0.10);
        }
    }

    printf("\nBonus applied successfully to all employees earning below %.2f!\n", threshold);
}

int main()
{
    Employee emp[100];
    int n, choice,i;

    printf("Enter number of employees: ");
    scanf("%d", &n);
    getchar();

    for ( i = 0; i < n; i++)
    {
        printf("\n--- Enter Details for Employee %d ---\n", i + 1);

        printf("ID: ");
        scanf("%d", &emp[i].id);
        getchar();

        printf("Name: ");
        fgets(emp[i].name, sizeof(emp[i].name), stdin);
        emp[i].name[strcspn(emp[i].name, "\n")] = '\0';

        printf("Designation: ");
        fgets(emp[i].designation, sizeof(emp[i].designation), stdin);
        emp[i].designation[strcspn(emp[i].designation, "\n")] = '\0';

        printf("Salary: ");
        scanf("%f", &emp[i].salary);
        getchar();
    }

    do
    {
        printf("\n===== MENU =====");
        printf("\n1. Display All Employees");
        printf("\n2. Find Highest Salary");
        printf("\n3. Search Employee");
        printf("\n4. Apply 10%% Bonus (Below Threshold)");
        printf("\n5. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            displayEmployees(emp, n);

        else if (choice == 2)
            findHighestSalary(emp, n);

        else if (choice == 3)
            searchEmployee(emp, n);

        else if (choice == 4)
        {
            float threshold;
            printf("Enter salary threshold: ");
            scanf("%f", &threshold);
            giveBonus(emp, n, threshold);
        }
        else if (choice == 5)
            printf("\nExiting Program...\n");

        else
            printf("\nInvalid Choice!\n");

    } while (choice != 5);

    return 0;
}
