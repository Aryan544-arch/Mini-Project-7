#include <stdio.h>
#include <string.h>
#include "file.h"
void addStudent()
{
    struct Student s;
    FILE *fp = fopen("data.bin", "ab");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';
    printf("Enter Marks: ");
    scanf("%f", &s.marks);
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    s.roll = (size / sizeof(s)) + 1;
    getchar();
    s.isDeleted = 0;
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
}

void viewDetails()
{
    struct Student s;
    FILE *fp = fopen("data.bin", "rb");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.isDeleted == 0)
        {
            printf("Name: %s\nRoll Number: %d\nMarks: %.2f\n", s.name, s.roll, s.marks);
        }
    }
    fclose(fp);
}

void searchStudent()
{
    struct Student s;
    FILE *fp = fopen("data.bin", "rb+");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    printf("Enter Roll Number to Search: ");
    int roll;
    scanf("%d", &roll);
    getchar();
    fseek(fp, (roll - 1) * sizeof(s), SEEK_SET);
    if (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll && s.isDeleted == 0)
        {
            printf("Name: %s\nRoll Number: %d\nMarks: %.2f\n", s.name, s.roll, s.marks);
        }
        else
        {
            printf("\nStudent Not Found\n");
        }
    }
    else
    {
        printf("\nStudent Not Found\n");
    }
    fclose(fp);
}

void updateMarks()
{
    struct Student s;
    FILE *fp = fopen("data.bin", "rb+");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    printf("Enter Roll Number and Marks: ");
    int roll;
    float marks;
    scanf("%d %f", &roll, &marks);
    getchar();
    fseek(fp, (roll - 1) * sizeof(s), SEEK_SET);
    if (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll && s.isDeleted == 0)
        {
            s.marks = marks;
            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            printf("\nMarks Updated\n");
        }
        else
        {
            printf("\nStudent Not Found\n");
        }
    }
    else
    {
        printf("\nStudent Not Found\n");
    }
    fclose(fp);
}

void deleteStudent()
{
    struct Student s;
    FILE *fp = fopen("data.bin", "rb+");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    printf("Enter Roll Number to Delete: ");
    int roll;
    scanf("%d", &roll);
    getchar();
    fseek(fp, (roll - 1) * sizeof(s), SEEK_SET);
    if (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.roll == roll)
        {
            if (s.isDeleted == 0)
            {
                s.isDeleted = 1;
                fseek(fp, -sizeof(s), SEEK_CUR);
                fwrite(&s, sizeof(s), 1, fp);
                printf("\nStatus Updated\n");
            }
            else
            {
                printf("\nRecord Already Deleted\n");
            }
        }
        else
        {
            printf("\nStudent Not Found\n");
        }
    }
    fclose(fp);
}

void activeStudents()
{
    int count = 0;
    struct Student s;
    FILE *fp = fopen("data.bin", "rb");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.isDeleted == 0)
        {
            count++;
        }
    }
    printf("\nTotal Active Students: %d", count);
    fclose(fp);
}

void displayTopper()
{
    struct Student s;
    FILE *fp = fopen("data.bin", "rb");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    float marks = -1;
    struct Student top;
    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (marks < s.marks && s.isDeleted == 0)
        {
            marks = s.marks;
            top = s;
        }
    }
    if (marks == -1)
    {
        printf("\nNo Students\n");
    }

    else
    {
        printf("Name: %s\nRoll Number: %d\nMarks: %.2f\n", top.name, top.roll, top.marks);
    }
    fclose(fp);
}

void deletedStudent()
{
    struct Student s;
    FILE *fp = fopen("data.bin", "rb");
    if (fp == NULL)
    {
        printf("\nFile Not Found\n");
        return;
    }
    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.isDeleted == 1)
        {
            printf("Name: %s\nRoll Number: %d\nMarks: %.2f\n", s.name, s.roll, s.marks);
        }
    }
    fclose(fp);
}