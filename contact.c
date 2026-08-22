#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
void remspaces(char *str)
{
    int i, j;

    for(i = 0; str[i] != '\0'; i++)
    {
        if((str[i] == ' ' || str[i] == '\t') &&
           (str[i + 1] == ' ' || str[i + 1] == '\t'))
        {
            for(j = i + 1; str[j] != '\0'; j++)
            {
                str[j] = str[j + 1];
            }
            i--;
        }
    }
}

int validateName(char *name)
{
    int i, flag = 0;

    for(i = 0; name[i] != '\0'; i++)
    {
        if(!(isalpha(name[i]) || name[i] == ' '))
            return 0;

        if(isalpha(name[i]))
            flag = 1;
    }

    return flag;
}


int validatePhone(char *phone)
{
    int i;

    if(strlen(phone) != 10)
        return 0;

    for(i = 0; phone[i] != '\0'; i++)
    {
        if(!isdigit(phone[i]))
            return 0;
    }

    if(phone[0] <'6'|| phone[0] > '9')
    {
        return 0;
    }

    return 1;
}

int validateEmail(char *email)
{
    int i;
    int at = 0, dot = 0;
    int atPos = -1, dotPos = -1;

    if(email[0] == '@' || email[0] == '.')
        return 0;

    for(i = 0; email[i] != '\0'; i++)
    {
        if(email[i] == '@')
        {
            at++;
            atPos = i;
        }
        else if(email[i] == '.')
        {
            dot++;
            dotPos = i;
        }
        else if(email[i] == ' ')
            return 0;

        else if(isalpha(email[i]) && !islower(email[i]))
            return 0;
    }

    if(at != 1)
        return 0;

    if(dot < 1)
        return 0;

    if(atPos == strlen(email) - 1)
        return 0;

    if(dotPos < atPos)
        return 0;

    if(dotPos == strlen(email) - 1)
        return 0;

    if(dotPos == atPos + 1)
        return 0;

    return 1;
}

int DuplicatePhone(AddressBook *addressBook, char *phone)
{
    int i;

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, phone) == 0)
            return 1;
    }

    return 0;
}

int DuplicateEmail(AddressBook *addressBook, char *email)
{
    int i;

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, email) == 0)
            return 1;
    }

    return 0;
}

int search(AddressBook *addressBook)
{
    int choice, i;
    char key[50];

    printf("\nSearch Contact By\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    while(1)
{
    printf("Enter your choice : ");

    if(scanf("%d", &choice) != 1)
    {
        printf("Invalid Choice!\n");

        while(getchar() != '\n');   // Clear input buffer
        continue;
    }

    if(choice >= 1 && choice <= 3)
        break;

    printf("Invalid Choice!\n");
}
    switch(choice)
    {
        case 1:
        {
            int match[100];
            int count = 0;
            int select;

            printf("Enter Name : ");
            scanf(" %[^\n]", key);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].name, key) == 0)
                {
                    match[count] = i;

                    printf("\n%d.\n", count + 1);
                    printf("Name  : %s\n", addressBook->contacts[i].name);
                    printf("Phone : %s\n", addressBook->contacts[i].phone);
                    printf("Email : %s\n", addressBook->contacts[i].email);

                    count++;
                }
            }

            if(count == 0)
                return -1;

            if(count == 1)
                return match[0];

            while(1)
            {
                printf("\nSelect Contact (1-%d): ", count);

                if(scanf("%d",&select) != 1)
                {
                    printf("Invalid Selection!\n");

                    while(getchar() != '\n');
                    continue;
                }

                if(select >= 1 && select <= count)
                    break;

                printf("Invalid Selection!\n");
            }

            return match[select - 1];
        }

        case 2:

            printf("Enter Phone Number : ");
            scanf("%s", key);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].phone, key) == 0)
                    return i;
            }

            break;

        case 3:

            printf("Enter Email : ");
            scanf("%s", key);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, key) == 0)
                    return i;
            }

            break;

        default:
            printf("Invalid Choice!\n");
    }

    return -1;
}
void listContacts(AddressBook *addressBook) 
{
        int i;

        if(addressBook->contactCount == 0)
        {
            printf("\nNo Contacts Found!\n");
            return;
        }

        printf("\n=====================================================================\n");
        printf("%-5s %-25s %-15s %-30s\n", "S.No", "Name", "Phone", "Email");
        printf("=====================================================================\n");

        for(i = 0; i < addressBook->contactCount; i++)
        {
            printf("%-5d %-25s %-15s %-30s\n",
                i + 1,
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
        }

        printf("=====================================================================\n");    
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
void createContact(AddressBook *addressBook)
{
	
    Contact contact;
    if(addressBook->contactCount == MAX_CONTACTS)
    {
        printf("Address Book is Full!\n");
        return;
    }

    do
    {
        printf("Enter Name : ");
        scanf(" %[^\n]", contact.name);

        remspaces(contact.name);

        if(!validateName(contact.name))
            printf("Invalid Name! Enter only alphabets and spaces.\n");

        
        
    }while(!validateName(contact.name));

    do
    {
        printf("Enter Phone Number : ");
        scanf("%s", contact.phone);

        if(!validatePhone(contact.phone))
            printf("Invalid Phone Number! Enter exactly 10 digits.\n");

        else if(DuplicatePhone(addressBook, contact.phone))
            printf("Phone Number already exists!\n");

    }while(!validatePhone(contact.phone) ||DuplicatePhone(addressBook, contact.phone));

    do
    {
        printf("Enter Email : ");
        scanf("%s", contact.email);

        if(!validateEmail(contact.email))
            printf("Invalid Email!\n");

        else if(DuplicateEmail(addressBook, contact.email))
            printf("Email already exists!\n");

    }while(!validateEmail(contact.email) ||DuplicateEmail(addressBook, contact.email));

    addressBook->contacts[addressBook->contactCount] = contact;
    addressBook->contactCount++;

   
    printf("\n--------------------------------------\n");
    printf("       CONTACT SAVED\n");
    printf("--------------------------------------\n");
    printf("Name  : %s\n", contact.name);
    printf("Phone : %s\n", contact.phone);
    printf("Email : %s\n", contact.email);
    printf("--------------------------------------\n");

    printf("\nContact Saved Successfully.\n");
}

void searchContact(AddressBook *addressBook) 
{
    int index = search(addressBook);

    if(index == -1)
    {
        printf("\nContact Not Found!\n");
        return;
    }

    printf("\nContact Found\n");
    printf("-----------------------------\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);
}



void editContact(AddressBook *addressBook)
{
	 int index, choice;

    index = search(addressBook);

    if(index == -1)
    {
        printf("\nContact Not Found!\n");
        return;
    }

    printf("\nContact Found\n");
    printf("-----------------------------\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email\n");
    while(1)
    {
        printf("Enter your choice : ");

        if(scanf("%d",&choice) != 1)
        {
            printf("Invalid Choice!\n");

            while(getchar()!='\n');
            continue;
        }

        if(choice>=1 && choice<=3)
            break;

        printf("Invalid Choice!\n");
    }
    switch(choice)
    {
        case 1:
        {
            char temp[50];

            do
            {
                printf("Enter New Name : ");
                scanf(" %[^\n]", temp);

                remspaces(temp);

                if(!validateName(temp))
                    printf("Invalid Name!\n");

            }while(!validateName(temp));

            strcpy(addressBook->contacts[index].name, temp);
            break;
        }
        case 2:
        {
            char temp[15];

            do
            {
                printf("Enter New Phone Number : ");
                scanf("%s", temp);

                if(!validatePhone(temp))
                    printf("Invalid Phone Number!\n");

                else if(strcmp(temp, addressBook->contacts[index].phone) != 0 &&
                        DuplicatePhone(addressBook, temp))
                    printf("Phone Number already exists!\n");

            }while(!validatePhone(temp) ||
                  (strcmp(temp, addressBook->contacts[index].phone) != 0 &&
                   DuplicatePhone(addressBook, temp)));

            strcpy(addressBook->contacts[index].phone, temp);
            break;
        }

        case 3:
        {
            char temp[50];

            do
            {
                printf("Enter New Email : ");
                scanf("%s", temp);

                if(!validateEmail(temp))
                    printf("Invalid Email!\n");

                else if(strcmp(temp, addressBook->contacts[index].email) != 0 &&
                        DuplicateEmail(addressBook, temp))
                    printf("Email already exists!\n");

            }while(!validateEmail(temp) ||
                  (strcmp(temp, addressBook->contacts[index].email) != 0 &&
                   DuplicateEmail(addressBook, temp)));

            strcpy(addressBook->contacts[index].email, temp);
            break;
        }

        default:
            printf("Invalid Choice!\n");
            return;
    }

    printf("\n--------------------------------------\n");
    printf("      CONTACT UPDATED\n");
    printf("--------------------------------------\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);
    printf("--------------------------------------\n");

    printf("\nContact Updated Successfully.\n");
}

void deleteContact(AddressBook *addressBook)
{
	 int index, i;
    char choice;

    index = search(addressBook);

    if(index == -1)
    {
        printf("\nContact Not Found!\n");
        return;
    }

    printf("\nContact Found\n");
    printf("-----------------------------\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    do
    {
        printf("\nAre you sure you want to delete? (Y/N): ");
        scanf(" %c",&choice);

        if(choice!='Y' && choice!='y' &&
        choice!='N' && choice!='n')
            printf("Invalid Choice!\n");

    }while(choice!='Y' && choice!='y' &&
        choice!='N' && choice!='n');
        
    if(choice == 'Y' || choice == 'y')
    {
        for(i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }

        addressBook->contactCount--;

        printf("\nContact Deleted Successfully.\n");
    }
    else if(choice == 'N' || choice == 'n')
    {
        printf("\nDeletion Cancelled.\n");
    }
   
}
