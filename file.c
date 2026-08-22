#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
   FILE *fp;
    int i;

    fp = fopen("contacts.txt", "w");

    if(fp == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    for(i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("\nContacts Saved Successfully.\n");
}

void loadContactsFromFile(AddressBook *addressBook) 
{
       FILE *fp;

    fp = fopen("contacts.txt", "r");

    if(fp == NULL)
    {
        return;    
    }

    while(fscanf(fp, "%49[^,],%10[^,],%49[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        addressBook->contactCount++;
    }

    fclose(fp);
}
