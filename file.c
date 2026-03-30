#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    /*void save_contact(addressbook *addressbook)
    file *fp=fopen("contact.txt","w");
    fprintf(fp,"%d\n",addressbook->contactcount);
    run a loop
    fprintf('%s %s %s\n",addressbook->contactcount[i].name.phone number.email)
    fclose*/
     FILE *fp = fopen("contacts.txt", "w");

    fprintf(fp, "%d\n", addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved successfully.\n");

    }

   
void loadContactsFromFile(AddressBook *addressBook) {
     // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
    /*void load_contact(addressbook *addressbook)
    file *fp=fopen("contact.txt","r");
    fscanf(fp,"%d\n",&addressbook->contactcount);
    fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressbook->contactcount[i].name.phone.email)
    fclose*/
     FILE *fp = fopen("contacts.txt", "r");

    // Read the number of contacts first
    fscanf(fp, "%d\n", &addressBook->contactCount);

    // Read each contact line by line
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    fclose(fp);
    printf("%d contacts loaded successfully in 'contacts.txt'.\n", addressBook->contactCount);

}
