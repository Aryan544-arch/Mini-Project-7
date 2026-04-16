#include <stdio.h>
#include "file.h"
int main()
{
    FILE *fp = fopen("data.bin", "wb");
    fclose(fp);
    while (1)
    {
        printf("\nPress:\n\n");
        printf("1 to Add Student Details\n");
        printf("2 to View All Students Details\n");
        printf("3 to Search Student by Roll Number\n");
        printf("4 to Update Student Marks\n");
        printf("5 to Delete Student Record\n");
        printf("6 to Count Total Active Students\n");
        printf("7 to Display Topper's Marks\n");
        printf("8 to show Deleted Students Record\n");
        printf("9 to exit\n");
        int ch;
        scanf("%d", &ch);
        getchar();
        switch (ch)
        {
        case 1:
        {
            addStudent();
            break;
        }
        case 2:
        {
            viewDetails();
            break;
        }
        case 3:
        {
            searchStudent();
            break;
        }
        case 4:
        {
            updateMarks();
            break;
        }
        case 5:
        {
            deleteStudent();
            break;
        }
        case 6:
        {
            activeStudents();
            break;
        }
        case 7:
        {
            displayTopper();
            break;
        }
        case 8:
        {
            deletedStudent();
            break;
        }
        case 9:
        {
            return 0;
        }
        default:
        {
            printf("\nWrong Input\n");
        }
        }
    }
}