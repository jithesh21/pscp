#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int rollNo;
    char name[50];
    char department[30];
    float cgpa;
};

void addStudent(void);
void displayStudents(void);
void searchStudent(void);

int main(void)
{
    int choice;
    do
    {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student Details\n");
        printf("2. Display Student Details\n");
        printf("3. Search Student by Name\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
    return 0;
}

void addStudent(void)
{
    struct Student s;
    FILE *fp;
    fp = fopen("students.dat", "ab");
    if (fp == NULL)
    {
        printf("Unable to open file.\n");
        return;
    }
    printf("Enter Roll Number: ");
    scanf("%d", &s.rollNo);
    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);
    printf("Enter Department: ");
    scanf(" %29[^\n]", s.department);
    printf("Enter CGPA: ");
    scanf("%f", &s.cgpa);
    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);
    printf("Student record added successfully.\n");
}

void displayStudents(void)
{
    struct Student s;
    FILE *fp;
    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("No student records found.\n");
        return;
    }
    printf("\n----- STUDENT DETAILS -----\n");
    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        printf("\nRoll Number: %d\n", s.rollNo);
        printf("Name: %s\n", s.name);
        printf("Department: %s\n", s.department);
        printf("CGPA: %.2f\n", s.cgpa);
    }
    fclose(fp);
}

void searchStudent(void)
{
    struct Student s;
    FILE *fp;
    char searchName[50];
    int found = 0;
    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("No student records found.\n");
        return;
    }
    printf("Enter the student name to search: ");
    scanf(" %49[^\n]", searchName);
    while (fread(&s, sizeof(struct Student), 1, fp) == 1)
    {
        if (strcmp(s.name, searchName) == 0)
        {
            printf("\nStudent Record Found!\n");
            printf("Roll Number: %d\n", s.rollNo);
            printf("Name: %s\n", s.name);
            printf("Department: %s\n", s.department);
            printf("CGPA: %.2f\n", s.cgpa);
            found = 1;
            break;
        }
    }
    if (found == 0)
    {
        printf("Student not found.\n");
    }
    fclose(fp);
}
