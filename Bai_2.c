#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

void inputContact(Contact contacts[], int *n)
{
    int addCount;
    int currentIndex = *n;

    printf("Nhap so luong lien he moi: ");
    scanf("%d", &addCount);
    getchar();

    for (int i = 0; i < addCount; i++)
    {
        printf("\nNhap thong tin lien he thu %d\n", currentIndex + i + 1);

        printf("Nhap ten lien he: ");
        fgets(contacts[currentIndex + i].name, 50, stdin);
        contacts[currentIndex + i].name[strcspn(contacts[currentIndex + i].name, "\n")] = 0;

        printf("Nhap so dien thoai: ");
        fgets(contacts[currentIndex + i].phoneNumber, 15, stdin);
        contacts[currentIndex + i].phoneNumber[strcspn(contacts[currentIndex + i].phoneNumber, "\n")] = 0;

        printf("Nhap email: ");
        fgets(contacts[currentIndex + i].email, 50, stdin);
        contacts[currentIndex + i].email[strcspn(contacts[currentIndex + i].email, "\n")] = 0;
    }

    *n += addCount;
}

void printContacts(Contact contacts[], int n)
{
    printf("\n***** DANH SACH LIEN HE *****\n");
    for (int i = 0; i < n; i++)
    {
        printf("(%d) Ten: %s | SDT: %s | Email: %s\n",
               i + 1, contacts[i].name, contacts[i].phoneNumber, contacts[i].email);
    }
}

void findContact(Contact contacts[], int size, char searchName[])
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp(contacts[i].name, searchName) == 0)
        {
            printf("\nTim thay lien he:\n");
            printf("Ten: %s\nSDT: %s\nEmail: %s\n",
                   contacts[i].name, contacts[i].phoneNumber, contacts[i].email);
            return;
        }
    }
    printf("\nKhong tim thay lien he '%s'\n", searchName);
}

void deleteContact(Contact contacts[], int *size, char searchName[])
{
    int found = 0;

    for (int i = 0; i < *size; i++)
    {
        if (strcmp(contacts[i].name, searchName) == 0)
        {
            found = 1;

            for (int j = i; j < *size - 1; j++)
            {
                contacts[j] = contacts[j + 1];
            }

            (*size)--;
            i--;
        }
    }

    if (found)
        printf("\nDa xoa cac lien he co ten '%s'\n", searchName);
    else
        printf("\nKhong tim thay lien he '%s' de xoa\n", searchName);
}

int main()
{
    Contact contacts[100];
    int n = 0;
    int choice;
    char searchName[50];

    while (1)
    {
        printf("\n***** MENU *****\n");
        printf("1. Them lien he moi\n");
        printf("2. Hien thi tat ca lien he\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat chuong trinh\n");
        printf("Lua chon cua ban: ");

        scanf("%d", &choice);
        getchar();

        if (choice != 1 && choice != 5 && n == 0)
        {
            printf("\nBan chua nhap danh sach lien he!\n");
            printf("Vui long chon 1 de nhap truoc.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            inputContact(contacts, &n);
            break;

        case 2:
            printContacts(contacts, n);
            break;

        case 3:
            printf("Nhap ten lien he can tim: ");
            fgets(searchName, 50, stdin);
            searchName[strcspn(searchName, "\n")] = 0;

            findContact(contacts, n, searchName);
            break;

        case 4:
            printf("Nhap ten lien he can xoa: ");
            fgets(searchName, 50, stdin);
            searchName[strcspn(searchName, "\n")] = 0;

            deleteContact(contacts, &n, searchName);
            break;

        case 5:
            printf("Thoat chuong trinh\n");
            return 0;

        default:
            printf("Lua chon khong hop le!\n");
        }
    }
}
