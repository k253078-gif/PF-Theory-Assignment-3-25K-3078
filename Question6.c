#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "members.dat"

// Student record structure
typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[10];
    char registrationDate[11]; // YYYY-MM-DD
    char dob[11];              // YYYY-MM-DD
    char interest[10];         // IEEE/ACM/Both
} Student;

// Function prototypes
int loadDatabase(Student **students);
int saveDatabase(Student *students, int numStudents);
int addStudent(Student *students, int *numStudents);
int updateStudent(Student *students, int numStudents);
int deleteStudent(Student **students, int *numStudents);
void viewAllStudents(Student *students, int numStudents);
void batchReport(Student *students, int numStudents);

int main() {
    Student *students = NULL;
    int numStudents = loadDatabase(&students);
    if (numStudents < 0) numStudents = 0;

    int choice;
    do {
        printf("\n=== IEEE/ACM Membership Manager ===\n");
        printf("1. Register New Student\n");
        printf("2. Update Student Info\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Generate Batch-Wise Report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        if (choice == 1) {
            if (addStudent(students, &numStudents)) {
                saveDatabase(students, numStudents);
            }
        } else if (choice == 2) {
            if (updateStudent(students, numStudents)) {
                saveDatabase(students, numStudents);
            }
        } else if (choice == 3) {
            if (deleteStudent(&students, &numStudents)) {
                saveDatabase(students, numStudents);
            }
        } else if (choice == 4) {
            viewAllStudents(students, numStudents);
        } else if (choice == 5) {
            batchReport(students, numStudents);
        } else if (choice == 6) {
            printf("Exiting program. Saving database...\n");
            saveDatabase(students, numStudents);
            free(students);
            break;
        } else {
            printf("Invalid choice! Try again.\n");
        }
    } while (1);

    return 0;
}

// Load database from file
int loadDatabase(Student **students) {
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) {
        printf("File not found. Starting with empty database.\n");
        *students = NULL;
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    int numStudents = fileSize / sizeof(Student);
    *students = malloc(numStudents * sizeof(Student));
    if (!*students) {
        printf("Memory allocation failed while loading database.\n");
        fclose(fp);
        return -1;
    }

    if (fread(*students, sizeof(Student), numStudents, fp) != numStudents) {
        printf("Error reading file.\n");
        free(*students);
        *students = NULL;
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return numStudents;
}

// Save database to file
int saveDatabase(Student *students, int numStudents) {
    FILE *fp = fopen(FILENAME, "wb");
    if (!fp) {
        printf("Error: Could not open file for writing.\n");
        return 0;
    }

    if (fwrite(students, sizeof(Student), numStudents, fp) != (size_t)numStudents) {
        printf("Error writing to file.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

// Add new student
int addStudent(Student *students, int *numStudents) {
    int idExists = 0;
    int studentID;
    char fullName[100], batch[20], membershipType[10], registrationDate[11], dob[11], interest[10];

    printf("Enter Student ID: ");
    scanf("%d", &studentID);
    getchar();

    // Check uniqueness
    int i;
    for (i = 0; i < *numStudents; i++) {
        if (students[i].studentID == studentID) {
            printf("Error: Student ID already exists.\n");
            return 0;
        }
    }

    printf("Full Name: ");
    fgets(fullName, sizeof(fullName), stdin);
    fullName[strcspn(fullName, "\n")] = '\0';

    printf("Batch (CS/SE/Cyber Security/AI): ");
    fgets(batch, sizeof(batch), stdin);
    batch[strcspn(batch, "\n")] = '\0';

    printf("Membership Type (IEEE/ACM): ");
    fgets(membershipType, sizeof(membershipType), stdin);
    membershipType[strcspn(membershipType, "\n")] = '\0';

    printf("Registration Date (YYYY-MM-DD): ");
    fgets(registrationDate, sizeof(registrationDate), stdin);
    registrationDate[strcspn(registrationDate, "\n")] = '\0';

    printf("Date of Birth (YYYY-MM-DD): ");
    fgets(dob, sizeof(dob), stdin);
    dob[strcspn(dob, "\n")] = '\0';

    printf("Interest (IEEE/ACM/Both): ");
    fgets(interest, sizeof(interest), stdin);
    interest[strcspn(interest, "\n")] = '\0';

    // realloc memory for new student
    Student *temp = realloc(students, (*numStudents + 1) * sizeof(Student));
    if (!temp) {
        printf("Memory allocation failed.\n");
        return 0;
    }
    students = temp;

    // Add new student
    students[*numStudents].studentID = studentID;
    strcpy(students[*numStudents].fullName, fullName);
    strcpy(students[*numStudents].batch, batch);
    strcpy(students[*numStudents].membershipType, membershipType);
    strcpy(students[*numStudents].registrationDate, registrationDate);
    strcpy(students[*numStudents].dob, dob);
    strcpy(students[*numStudents].interest, interest);

    (*numStudents)++;

    printf("Student registered successfully.\n");
    return 1;
}

// Update student
int updateStudent(Student *students, int numStudents) {
    int studentID;
    printf("Enter Student ID to update: ");
    scanf("%d", &studentID);
    getchar();

    int i;
    for (i = 0; i < numStudents; i++) {
        if (students[i].studentID == studentID) {
            printf("Updating Student: %s\n", students[i].fullName);
            printf("New Batch (CS/SE/Cyber Security/AI): ");
            fgets(students[i].batch, sizeof(students[i].batch), stdin);
            students[i].batch[strcspn(students[i].batch, "\n")] = '\0';

            printf("New Membership Type (IEEE/ACM): ");
            fgets(students[i].membershipType, sizeof(students[i].membershipType), stdin);
            students[i].membershipType[strcspn(students[i].membershipType, "\n")] = '\0';

            printf("Student information updated.\n");
            return 1;
        }
    }

    printf("Student ID not found.\n");
    return 0;
}

// Delete student
int deleteStudent(Student **students, int *numStudents) {
    int studentID;
    printf("Enter Student ID to delete: ");
    scanf("%d", &studentID);
    getchar();

    int i;
    for (i = 0; i < *numStudents; i++) {
        if ((*students)[i].studentID == studentID) {
            // shift remaining students
            memmove(&(*students)[i], &(*students)[i + 1], (*numStudents - i - 1) * sizeof(Student));
            (*numStudents)--;

            // shrink memory
            Student *temp = realloc(*students, (*numStudents) * sizeof(Student));
            if (temp || *numStudents == 0) {
                *students = temp;
            }

            printf("Student deleted successfully.\n");
            return 1;
        }
    }

    printf("Student ID not found.\n");
    return 0;
}

// View all students
void viewAllStudents(Student *students, int numStudents) {
    if (numStudents == 0) {
        printf("No student records found.\n");
        return;
    }

    int i;
    printf("\n%-5s %-20s %-20s %-10s %-12s %-12s %-10s\n", 
           "ID", "Full Name", "Batch", "Membership", "Reg Date", "DOB", "Interest");
    for (i = 0; i < numStudents; i++) {
        printf("%-5d %-20s %-20s %-10s %-12s %-12s %-10s\n",
               students[i].studentID,
               students[i].fullName,
               students[i].batch,
               students[i].membershipType,
               students[i].registrationDate,
               students[i].dob,
               students[i].interest);
    }
}

// Batch-wise report
void batchReport(Student *students, int numStudents) {
    char batch[20], interest[10];
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    getchar(); // consume leftover newline
    fgets(batch, sizeof(batch), stdin);
    batch[strcspn(batch, "\n")] = '\0';

    printf("Enter Interest (IEEE/ACM/Both): ");
    fgets(interest, sizeof(interest), stdin);
    interest[strcspn(interest, "\n")] = '\0';

    int i, found = 0;
    printf("\nBatch-Wise Report for %s students with interest %s\n", batch, interest);
    printf("%-5s %-20s %-20s %-10s %-12s %-12s %-10s\n", 
           "ID", "Full Name", "Batch", "Membership", "Reg Date", "DOB", "Interest");
    for (i = 0; i < numStudents; i++) {
        if (strcmp(students[i].batch, batch) == 0 && strcmp(students[i].interest, interest) == 0) {
            printf("%-5d %-20s %-20s %-10s %-12s %-12s %-10s\n",
                   students[i].studentID,
                   students[i].fullName,
                   students[i].batch,
                   students[i].membershipType,
                   students[i].registrationDate,
                   students[i].dob,
                   students[i].interest);
            found = 1;
        }
    }

    if (!found) {
        printf("No records found for this criteria.\n");
    }
}

