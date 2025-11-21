#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char name[50];
    int age;
    float grade;
} Student;

void inputStudents(Student students[], int *n)
{
    int index;
    int currentIndex = *n;
    printf("Nhap so luong hoc sinh: ");
    scanf("%d", &index);
    getchar();

    for (int i = 0; i < index; i++)
    {
        printf("\nNhap thong tin hoc sinh thu %d\n", currentIndex + i + 1);

        printf("Nhap ten hoc sinh: ");
        fgets(students[currentIndex + i].name, 50, stdin);
        students[currentIndex + i].name[strcspn(students[currentIndex + i].name, "\n")] = 0;

        printf("Nhap tuoi hoc sinh: ");
        scanf("%d", &students[currentIndex + i].age);
        getchar();

        printf("Nhap diem trung binh cua hoc sinh: ");
        scanf("%f", &students[currentIndex + i].grade);
        getchar();
    }
    (*n) += index;
}

void printStudents(Student students[], int n)
{
    printf("\n*****DANH SACH HOC SINH ****\n");
    for (int i = 0; i < n; i++)
    {
        printf(" Ten: %s | Tuoi: %d | Diem Trung Binh: %.2f", students[i].name, students[i].age, students[i].grade);
    }
}

float average(Student students[], int n)
{
    float sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += students[i].grade;
    }
    float averageValue = sum / n;
    return averageValue;
}

int main()
{
    Student students[100];
    int n = 0;
    int choice;

    while (1)
    {
        printf("\n*****MENU*****\n");
        printf("1. Nhap thong tin cua hoc sinh\n");
        printf("2. Hien thi thong tin cua hoc sinh\n");
        printf("3. Diem trung binh cua tat ca hoc sinh\n");
        printf("4. Thoat chuong trinh\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        if (choice != 1 && choice != 4 && n == 0)
        {
            printf("\nBan chua nhap danh sach sach!\n");
            printf("Vui long chon 1 de nhap truoc.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            inputStudents(students, &n);
            break;
        case 2:
            printStudents(students, n);
            break;
        case 3:
            float avg = average(students, n);
            printf("Diem trung binh cua tat ca hoc sinh la: %.2f\n", avg);
            break;
        case 4:
            printf("Thoat chuong trinh\n");
            return 0;
        default:
            printf("Lua chon khong hop le!\n");
        }
    }
}