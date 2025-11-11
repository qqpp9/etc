#include <stdio.h>
#include <string.h>
#define MAX_STUDENTS 100
#define MAX_SUBJECTS 5
struct Student {
    int rollNo;
    char name[50];
    char program[30];
    char course[30];
    int marks[MAX_SUBJECTS];
    int total;
    float average;
};
int n = 0;  // current number of students
struct Student students[MAX_STUDENTS];
const char *subjectNames[MAX_SUBJECTS] = {"EC", "DSA", "MII", "DE", "DM"};

void calculateTotalAndAverage(struct Student *s)
 {
    s->total = 0;
    for (int i = 0; i < MAX_SUBJECTS; i++) {
        s->total += s->marks[i];
    }
    s->average = (float)s->total / MAX_SUBJECTS;
}
void appendStudent() {
    if (n >= MAX_STUDENTS) {
        printf("Student database is full!\n");
        return;    }
    printf("\nEnter details for student %d\n", n + 1);
    printf("Roll No: ");
    scanf("%d", &students[n].rollNo);
    getchar(); // flush newline
    printf("Name: ");
    fgets(students[n].name, sizeof(students[n].name), stdin);
    students[n].name[strcspn(students[n].name, "\n")] = '\0';

    printf("Program: ");
    fgets(students[n].program, sizeof(students[n].program), stdin);
    students[n].program[strcspn(students[n].program, "\n")] = '\0';

    printf("Course: ");
    fgets(students[n].course, sizeof(students[n].course), stdin);
    students[n].course[strcspn(students[n].course, "\n")] = '\0';

    for (int j = 0; j < MAX_SUBJECTS; j++) {
        printf("Marks for Subject %d: ", j + 1);
        scanf("%d", &students[n].marks[j]);
    }

    calculateTotalAndAverage(&students[n]);
    n++;
    printf("Student added successfully!\n");
}

void displayStudents() {
    if (n == 0) {
        printf("No records to display!\n");
        return;
    }

printf("\n%-5s %-20s %-15s %-15s %-3s %-3s %-3s %-3s %-3s %-3s %-3s\n", "Roll", "Name", "Program", "Course", "EC","DSA","MII","DE","DM","Total","Average");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-15s %-15s ", students[i].rollNo, students[i].name, students[i].program, students[i].course);
        for (int j = 0; j < MAX_SUBJECTS; j++) {
            printf("%4d", students[i].marks[j]);
        }
        printf(" %-8d %-8.2f\n", students[i].total, students[i].average); 
   }
}

void searchStudent() {
    int roll;
    printf("Enter roll number to search: ");
    scanf("%d", &roll);
    for (int i = 0; i < n; i++) {
        if (students[i].rollNo == roll) {
            printf("\nStudent found:\n");
            printf("Roll No: %d\n", students[i].rollNo);
            printf("Name: %s\n", students[i].name);
            printf("Program: %s\n", students[i].program);
            printf("Course: %s\n", students[i].course);
            for (int j = 0; j < MAX_SUBJECTS; j++) {
                printf("Marks for Subject %d: %d\n", j + 1, students[i].marks[j]);
            }
            printf("Total: %d\n", students[i].total);
            printf("Average: %.2f\n", students[i].average);
            return;
        }
    }
    printf("Student with Roll No %d not found.\n", roll);
}

void sortStudentsByAverage() {
    struct Student temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].average < students[j + 1].average) {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    printf("Students sorted by average marks in descending order.\n");
}

void modifyStudent() {
    int roll, found = 0;
    printf("Enter roll number to modify: ");
    scanf("%d", &roll);

    for (int i = 0; i < n; i++) {
        if (students[i].rollNo == roll) {
            found = 1;
            printf("Enter new details for Roll No %d\n", roll);

            getchar(); // flush newline
            printf("Name: ");
            fgets(students[i].name, sizeof(students[i].name), stdin);
            students[i].name[strcspn(students[i].name, "\n")] = '\0';

            printf("Program: ");
            fgets(students[i].program, sizeof(students[i].program), stdin);
            students[i].program[strcspn(students[i].program, "\n")] = '\0';

            printf("Course: ");
            fgets(students[i].course, sizeof(students[i].course), stdin);
            students[i].course[strcspn(students[i].course, "\n")] = '\0';

            for (int j = 0; j < MAX_SUBJECTS; j++) {
                printf("Marks for Subject %d: ", j + 1);
                scanf("%d", &students[i].marks[j]);
            }

            calculateTotalAndAverage(&students[i]);
            printf("Student record updated.\n");
            break;
        }
    }

    if (!found) {
        printf("Student with Roll No %d not found.\n", roll);
    }
}

int main() {
    int choice;

    do {
        printf("\n=== Student Result Management System ===\n");
        printf("1. Add New Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by Roll No\n");
        printf("4. Sort Students by Average\n");
        printf("5. Modify Student Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: appendStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: sortStudentsByAverage(); break;
            case 5: modifyStudent(); break;
            case 6: printf("Exiting program.\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}