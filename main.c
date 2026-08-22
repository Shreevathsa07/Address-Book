#include <stdio.h>
#include "contact.h"
#include "file.h"

int main()
{
    int choice;
    AddressBook addressBook;

    initialize(&addressBook);

    while(1)
    {
        printf("\n=========================================\n");
        printf("         ADDRESS BOOK MENU\n");
        printf("=========================================\n");
        printf("1. Create Contact\n");
        printf("2. Search Contact\n");
        printf("3. Edit Contact\n");
        printf("4. Delete Contact\n");
        printf("5. List Contacts\n");
        printf("6. Save Contacts and Exit\n");
        printf("=========================================\n");
        printf("Enter your choice : ");

        if(scanf("%d", &choice) != 1)
        {
            printf("\nInvalid choice! Please enter a number.\n");

            while(getchar() != '\n');

            continue;
        }

        switch(choice)
        {
            case 1:
                createContact(&addressBook);
                break;

            case 2:
                searchContact(&addressBook);
                break;

            case 3:
                editContact(&addressBook);
                break;

            case 4:
                deleteContact(&addressBook);
                break;

            case 5:
                listContacts(&addressBook);
                break;

            case 6:
                printf("\nSaving contacts...\n");
                saveContactsToFile(&addressBook);
                printf("Contacts saved successfully.\n");
                printf("Exiting Address Book...\n");
                return 0;

            default:
                printf("\nInvalid choice! Please enter a number between 1 and 6.\n");
        }
    }

    return 0;
}