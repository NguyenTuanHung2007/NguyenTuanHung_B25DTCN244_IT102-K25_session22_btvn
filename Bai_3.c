#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Birthday
{
    int day;
    int month;
    int year;
};

typedef struct
{
    char id[20];
    char name[50];
    struct Birthday birthday;
    char address[50];
    char phoneNumber[20];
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

        printf("Nhap ma sinh vien: ");
        fgets(students[currentIndex + i].id, 20, stdin);
        students[currentIndex + i].id[strcspn(students[currentIndex + i].id, "\n")] = 0;

        printf("Nhap ten hoc sinh: ");
        fgets(students[currentIndex + i].name, 50, stdin);
        students[currentIndex + i].name[strcspn(students[currentIndex + i].name, "\n")] = 0;

        printf("Nhap ngay/thang/nam sinh cua hoc sinh: ");
        scanf("%d %d %d", &students[currentIndex + i].birthday.day, &students[currentIndex + i].birthday.month, &students[currentIndex + i].birthday.year);
        getchar();

        printf("Nhap dia chi cua hoc sinh: ");
        fgets(students[currentIndex + i].address, 50, stdin);
        students[currentIndex + i].address[strcspn(students[currentIndex + i].address, "\n")] = 0;

        printf("Nhap SDT cua hoc sinh: ");
        fgets(students[currentIndex + i].phoneNumber, 50, stdin);
        students[currentIndex + i].phoneNumber[strcspn(students[currentIndex + i].phoneNumber, "\n")] = 0;
    }
    (*n) += index;
}

void printStudents(Student students[], int n)
{
    printf("\n*****DANH SACH HOC SINH ****\n");
    for (int i = 0; i < n; i++)
    {
        printf(" Ma HS: %s | Ten: %s | DoB: %d/%d/%d | Dia chi: %s | Dien thoai: %s\n", students[i].id, students[i].name, students[i].birthday.day, students[i].birthday.month, students[i].birthday.year, students[i].address, students[i].phoneNumber);
    }
}

void addStudent(Student students[], int *n)
{
    printf("\n***** Them hoc sinh moi *****\n");
    inputStudents(students, n);
}

void deleteStudent(Student students[], int *n, char id[])
{
    printf("\n*****Xoa hoc sinh theo ma *****\n");
    int found = 0;
    for (int i = 0; i < *n; i++)
    {
        if (strcmp(students[i].id, id) == 0)
        {
            found = 1;
            for (int j = i; j < *n - 1; j++)
                students[j] = students[j + 1];
            (*n)--;
            printf("Da xoa hoc sinh co ma \"%s\".\n", id);
            return;
        }
    }
    if (!found)
        printf("Khong tim thay ma hoc sinh \"%s\".\n", id);
}

void updateStudent(Student students[], int n, char id[]){
    printf("\n***** Cap nhat thong tin theo ma hoc sinh *****\n");
    for(int i = 0; i < n; i++){
        if(strcmp(students[i].id, id) == 0){
            printf("Nhap ma sinh vien: ");
            fgets(students[i].id, 20, stdin);
            students[i].id[strcspn(students[i].id, "\n")] = 0;

            printf("Nhap ten hoc sinh: ");
            fgets(students[i].name, 50, stdin);
            students[i].name[strcspn(students[i].name, "\n")] = 0;

            printf("Nhap ngay/thang/nam sinh cua hoc sinh: ");
            scanf("%d %d %d", &students[i].birthday.day, &students[i].birthday.month, &students[i].birthday.year);
            getchar();

            printf("Nhap dia chi cua hoc sinh: ");
            fgets(students[i].address, 50, stdin);
            students[i].address[strcspn(students[i].address, "\n")] = 0;

            printf("Nhap SDT cua hoc sinh: ");
            fgets(students[i].phoneNumber, 50, stdin);
            students[i].phoneNumber[strcspn(students[i].phoneNumber, "\n")] = 0;

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay ma hoc sinh \"s\".\n");
}

void sortByname(Student students[], int n){
    printf("\n***** Sap xep hoc sinh theo ho ten (A-Z) *****\n");
    Student temp;
    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            if(strcmp(students[i].name, students[j].name) > 0){
                temp = students[i];
                students[i] = students[j];
                students[j] = temp;

            }
        }
    }
    printf("Sap xep ten thanh cong !\n");
}

void searchById(Student students[], int n, char search[]){
    printf("\n***** Tim kiem hoc sinh theo ma hoc sinh *****\n");
    for (int i = 0; i < n; i++){
        if (strcmp(students[i].id, search) == 0){
            printf("Tim thay hoc sinh\n");
            printf("Ma: %s | Ten: %s | DoB: %s | Dia chi: %s | SDT: %s\n");
        }
    }
    printf("Khong tim thay hoc sinh\n");
}

int main()
{
    Student students[100];
    int n = 0;
    int choice;
    char search[50];
    while (1)
    {
        printf("\n***** MENU *****\n");
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc vien\n");
        printf("3. Them hoc sinh vao cuoi danh sach\n");
        printf("4. Xoa hoc sinh theo ma hoc sinh\n");
        printf("5. Cap nhat thong tin theo ma hoc sinh\n");
        printf("6. Sap xep hoc sinh theo ho ten (A-Z)\n");
        printf("7. Tim kiem hoc sinh theo ma hoc sinh\n");
        printf("8. Thoat chuong trinh\n");
        printf("Lua chon cua ban: ");

        scanf("%d", &choice);
        getchar();

        if (choice != 1 && choice != 8 && n == 0)
        {
            printf("\nBan chua nhap danh sach lien he!\n");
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
            addStudent(students, &n);
            break;

        case 4:
            printf("Nhap vao ma hoc sinh muon xoa: ");
            fgets(search, 50, stdin);
            search[strcspn(search, "\n")] = 0;
            deleteStudent(students, &n, search);
            break;

        case 5:
            printf("Nhap vao ma hoc sinh muon cap nhat: ");
            fgets(search, 50, stdin);
            search[strcspn(search, "\n")] = 0;
            updateStudent(students, n, search);
            break;
        case 6:
            sortByname(students, n);
            break;
        case 7:
            printf("Nhap vao ma hoc sinh muon tim kiem: ");
            fgets(search, 50, stdin);
            search[strcspn(search, "\n")] = 0;
            searchById(students, n, search);
            break;
        case 8:
            printf("Thoat chuong trinh !\n");
            return 0;

        default:
            printf("Lua chon khong hop le!\n");
        }
    }
}