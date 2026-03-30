#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    int total = addressBook->contactCount;

    printf("\n==============================================================\n");
    printf("                         CONTACT LIST                         \n");
    printf("==============================================================\n");

    if (total == 0)
    {
        printf("No contacts available.\n");
        printf("==============================================================\n");
        return;
    }

    // Table header
    printf("%-25s | %-12s | %-30s\n", "NAME", "PHONE", "EMAIL");
    printf("--------------------------------------------------------------\n");

    // Table rows
    for (int i = 0; i < total; i++)
    {
        printf("%-25s | %-12s | %-30s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("==============================================================\n");
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
   
    
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
    
}



void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts
    name-upper,lower,space
    phone-10 digit number
    email-no upper at last check @gmail.com present or not
    (phone and email should be unique-run a loop contactcount times) */
   Contact newContact;
    int i;

    // Name input and validation
    while (1) {
        printf("Enter Name: ");
        getchar();  // clear buffer
        fgets(newContact.name, sizeof(newContact.name), stdin);
        newContact.name[strcspn(newContact.name, "\n")] = '\0';

        int valid = 1;
        for (i = 0; newContact.name[i] != '\0'; i++) {
            char ch = newContact.name[i];
            if (!((ch >= 'A' && ch <= 'Z') ||
                  (ch >= 'a' && ch <= 'z') ||
                   ch == ' ')) {
                valid = 0;
                break;
            }
        }

        if (valid)
            break;

        printf("Invalid name! Only letters and spaces allowed. Try again.\n");
    }

    // Phone input and validation
     while (1) {
        printf("Enter Phone (10 digits): ");
        scanf("%s", newContact.phone);

        if (strlen(newContact.phone) != 10) {
            printf("Phone must be exactly 10 digits! Try again.\n");
            continue;
        }

        int allDigits = 1;
        for (i = 0; i < 10; i++) {
            if (newContact.phone[i] < '0' || newContact.phone[i] > '9') {
                allDigits = 0;
                break;
            }
        }
        if (!allDigits) {
            printf("Only digits allowed! Try again.\n");
            continue;
        }
//check the number is unique
        int duplicate = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].phone, newContact.phone) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("Phone number already exists! Enter another.\n");
            continue;
        }

        break;  // Valid phone
    }

    // Email input and validation
    while (1) {
        printf("Enter Email: ");
        scanf("%s", newContact.email);

        int len = strlen(newContact.email);

        if (strstr(newContact.email, "@gmail.com") == NULL) {
            printf("Email must contain '@gmail.com'! Try again.\n");
            continue;
        }


        int duplicate = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].email, newContact.email) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("Email already exists! Enter another.\n");
            continue;
        }

        break;  // Valid email
    }

    // Add contact
    addressBook->contacts[addressBook->contactCount++] = newContact;
    printf("Contact created successfully!\n");
    
}

void searchContact(AddressBook *addressBook) 
{
    int choice, i, flag = 0;
    char input[50];

    printf("Search by:\n");
    printf("1. Name\n2. Phone Number\n3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    switch(choice)
    {
        case 1:
            printf("Enter name to search : ");
            scanf("%[^\n]", input);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcasestr(addressBook->contacts[i].name, input) != NULL)
                {
                    if(flag == 0)
                        printf("\nMatching contacts:\n");

                    printf("\n--- Contact %d ---\n", flag + 1);
                    printf("Name : %s\n", addressBook->contacts[i].name);
                    printf("Phone: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);

                    flag++;
                }
            }
            break;

        case 2:
            printf("Enter phone number to search : ");
            scanf("%s", input);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].phone, input) != NULL)
                {
                    printf("\nContact found:\n");
                    printf("Name: %s\nPhone: %s\nEmail: %s\n", 
                           addressBook->contacts[i].name, 
                           addressBook->contacts[i].phone, 
                           addressBook->contacts[i].email);
                    flag = 1;
                }
            }
            break;

        case 3:
            printf("Enter email to search : ");
            scanf("%s", input);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].email, input) != NULL)
                {
                    printf("\nContact found:\n");
                    printf("Name: %s\nPhone: %s\nEmail: %s\n", 
                           addressBook->contacts[i].name, 
                           addressBook->contacts[i].phone, 
                           addressBook->contacts[i].email);
                    flag = 1;
                }
            }
            break;

        default:
            printf("Invalid choice.\n");
            return;
    }

    if(flag == 0)
        printf("Contact not found.\n");
}



void editContact(AddressBook *addressBook)
{
    int choice;
    char searchTerm[50];

    printf("Search contact to edit by:\n");
    printf("1. Name\n2. Phone\n3. Email\nEnter your choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    printf("Enter the value to search: ");
    fgets(searchTerm, sizeof(searchTerm), stdin);
    searchTerm[strcspn(searchTerm, "\n")] = '\0'; // remove newline

    int matchedIndexes[100];
    int matchCount = 0;

    // Search for all matching contacts
    for (int i = 0; i < addressBook->contactCount; i++) 
    {
        int match = 0;

        if (choice == 1) { 
        // Case-insensitive name search
        if (strcasecmp(addressBook->contacts[i].name, searchTerm) == 0)
            match = 1;
    }
        else if (choice == 2 && strcmp(addressBook->contacts[i].phone, searchTerm) == 0)
            match = 1;
        else if (choice == 3 && strcmp(addressBook->contacts[i].email, searchTerm) == 0)
            match = 1;

        if (match) {
            matchedIndexes[matchCount++] = i;
        }
    }

    if (matchCount == 0) {
        printf("No matching contact found.\n");
        return;
    }

    // If more than one match, show user choices
    int selected = 0;

    if (matchCount > 1) {
        printf("\nMultiple contacts found:\n");

        for (int i = 0; i < matchCount; i++) {
            int idx = matchedIndexes[i];
            printf("%d) Name: %s | Phone: %s | Email: %s\n",
                   i + 1,
                   addressBook->contacts[idx].name,
                   addressBook->contacts[idx].phone,
                   addressBook->contacts[idx].email);
        }

        printf("Enter the number of the contact you want to edit: ");
        scanf("%d", &selected);
        getchar();

        if (selected < 1 || selected > matchCount) {
            printf("Invalid selection.\n");
            return;
        }

        selected -= 1; // convert to index
    }

    int indexToEdit = matchedIndexes[selected];

    int editChoice;
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n2. Phone\n3. Email\nEnter your choice: ");
    scanf("%d", &editChoice);
    getchar();

    switch (editChoice) {
        case 1:
            printf("Enter new name: ");
            fgets(addressBook->contacts[indexToEdit].name,
                  sizeof(addressBook->contacts[indexToEdit].name), stdin);
            addressBook->contacts[indexToEdit].name[
                strcspn(addressBook->contacts[indexToEdit].name, "\n")] = '\0';
            break;

        case 2:
            printf("Enter new phone: ");
            fgets(addressBook->contacts[indexToEdit].phone,
                  sizeof(addressBook->contacts[indexToEdit].phone), stdin);
            addressBook->contacts[indexToEdit].phone[
                strcspn(addressBook->contacts[indexToEdit].phone, "\n")] = '\0';
            break;

        case 3:
            printf("Enter new email: ");
            fgets(addressBook->contacts[indexToEdit].email,
                  sizeof(addressBook->contacts[indexToEdit].email), stdin);
            addressBook->contacts[indexToEdit].email[
                strcspn(addressBook->contacts[indexToEdit].email, "\n")] = '\0';
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    printf("Contact updated successfully!\n");
}
void deleteContact(AddressBook *addressBook)
{
    int choice;
    char searchTerm[50];

    printf("Delete by:\n1. Name\n2. Phone\n3. Email\nEnter your choice: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    printf("Enter the value to delete: ");
    fgets(searchTerm, sizeof(searchTerm), stdin);
    searchTerm[strcspn(searchTerm, "\n")] = '\0'; // remove newline

    int matchedIndexes[100];
    int matchCount = 0;

    // Step 1: Find all matches
    for (int i = 0; i < addressBook->contactCount; i++) {
        int match = 0;

        if (choice == 1) {
            if (strcasecmp(addressBook->contacts[i].name, searchTerm) == 0)
                match = 1;
        }
        else if (choice == 2) {
            if (strcmp(addressBook->contacts[i].phone, searchTerm) == 0)
                match = 1;
        }
        else if (choice == 3) {
            if (strcasecmp(addressBook->contacts[i].email, searchTerm) == 0)
                match = 1;
        }

        if (match)
            matchedIndexes[matchCount++] = i;
    }

    // Step 2: No match found
    if (matchCount == 0) {
        printf("Contact not found.\n");
        return;
    }

    int selected = 0;

    // Step 3: If more than one match → show list
    if (matchCount > 1) {
        printf("\nMultiple contacts found:\n");

        for (int i = 0; i < matchCount; i++) {
            int idx = matchedIndexes[i];

            printf("%d) Name: %s | Phone: %s | Email: %s\n",
                   i + 1,
                   addressBook->contacts[idx].name,
                   addressBook->contacts[idx].phone,
                   addressBook->contacts[idx].email);
        }

        printf("Enter the number of the contact you want to delete: ");
        scanf("%d", &selected);
        getchar();

        if (selected < 1 || selected > matchCount) {
            printf("Invalid selection.\n");
            return;
        }

        selected -= 1;  // convert to array index
    }

    // Step 4: Delete the selected contact
    int indexToDelete = matchedIndexes[selected];

    for (int j = indexToDelete; j < addressBook->contactCount - 1; j++) {
        addressBook->contacts[j] = addressBook->contacts[j + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully!\n");
}

