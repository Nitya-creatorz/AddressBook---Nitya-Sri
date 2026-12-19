#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

// PHONE VALIDATION

int validatePhone(AddressBook *addressBook, char phone[], int index)
{
    int valid = 1;

    if (strlen(phone) == 10)
    {
        if (phone[0] >= '6' && phone[0] <= '9')
        {
            for (int i = 0; phone[i] != '\0'; i++)
            {
                if (phone[i] >= '0' && phone[i] <= '9')
                {
                    valid = 1;
                }
                else
                {
                    valid = 0;
                    break;
                }
            }
        }
        else
        {
            valid = 0;
        }
    }
    else
    {
        valid = 0;
    }

    if (valid == 1)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (i != index)
            {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0)
                {
                    valid = 0;
                    break;
                }
            }
        }
    }

    return valid;
}

// EMAIL VALIDATION

int validateEmail(AddressBook *addressBook, char email[], int index)
{
    int count = 0;
    int valid = 0;
    int flag = 0;

    char *at = NULL;
    char *dot = NULL;

    for (int i = 0; email[i] != '\0'; i++)
    {
        if (email[i] >= 'A' && email[i] <= 'Z')
        {
            return 0;
        }

        if (email[i] == '@')
        {
            count++;
            at = &email[i];
        }
    }

    if (count == 1)
    {
        if (email[0] >= 'a' && email[0] <= 'z')
        {
            dot = strstr(at + 1, ".com");

            if (dot != NULL)
            {
                if (dot > at + 1 && dot[4] == '\0')
                {
                    flag = 1;

                    for (char *p = at + 1; p < dot; p++)
                    {
                        if (*p < 'a' || *p > 'z')
                        {
                            flag = 0;
                            break;
                        }
                    }

                    if (flag == 1)
                    {
                        valid = 1;
                    }
                }
            }
        }
    }

    if (valid == 1)
    {
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (i != index)
            {
                if (strcmp(addressBook->contacts[i].email, email) == 0)
                {
                    valid = 0;
                    break;
                }
            }
        }
    }

    return valid;
}

// COMMON SEARCH FUNCTION

int findContact(AddressBook *addressBook, int choice, char search[], int matched[])
{
    int found = 0;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (choice == 1)
        {
            if (strstr(addressBook->contacts[i].name, search) != NULL)
            {
                matched[found] = i;
                found++;
            }
        }
        else if (choice == 2)
        {
            if (strstr(addressBook->contacts[i].phone, search) != NULL)
            {
                matched[found] = i;
                found++;
            }
        }
        else if (choice == 3)
        {
            if (strstr(addressBook->contacts[i].email, search) != NULL)
            {
                matched[found] = i;
                found++;
            }
        }
    }

    printf("\n\t\tSEARCH RESULTS\n");
    printf("============================================================\n");

    printf("%-5s %-16s %-15s %-25s\n",
           "S.No", "NAME", "PHONE", "EMAIL");

    printf("------------------------------------------------------------\n");

    for (int i = 0; i < found; i++)
    {
        int index = matched[i];

        printf("%-5d %-16s %-15s %-25s\n",
               i + 1,
               addressBook->contacts[index].name,
               addressBook->contacts[index].phone,
               addressBook->contacts[index].email);
    }

    printf("------------------------------------------------------------\n");
    printf("\n\t\t%d CONTACTS FOUND\n", found);
    printf("============================================================\n");

    return found;
}

// LIST CONTACTS

void listContacts(AddressBook *addressBook)
{
    printf("\n");
    printf("\t\t\tADDRESS BOOK\n");
    printf("==========================================================================\n");

    printf("%-8s %-20s %-18s %-30s\n",
           "S.No", "NAME", "PHONE NUMBER", "EMAIL ID");

    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%-8d %-20s %-18s %-30s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("--------------------------------------------------------------------------\n");

    printf("\t\tTOTAL CONTACTS : %d\n", addressBook->contactCount);

    printf("==========================================================================\n");
}

// INITIALIZE

void initialize(AddressBook *addressBook)
{
    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
}

// SAVE AND EXIT

void saveAndExit(AddressBook *addressBook)
{
    // saveContactsToFile(addressBook);
}

// CREATE CONTACT

void createContact(AddressBook *addressBook)
{
    char temp[50];
    int valid;
    int count = addressBook->contactCount;

    if (count == MAX_CONTACTS)
    {
        printf("Address Book is full\n");
        return;
    }

    printf("Enter the name: ");
    scanf(" %49[^\n]", addressBook->contacts[count].name);

    for (int i = 0; addressBook->contacts[count].name[i] != '\0'; i++)
    {
        if (addressBook->contacts[count].name[i] >= 'a' &&
            addressBook->contacts[count].name[i] <= 'z')
        {
            addressBook->contacts[count].name[i] =
                addressBook->contacts[count].name[i] - 32;
        }
    }

    do
    {
        printf("Enter the phone no: ");
        scanf("%49s", temp);

        valid = validatePhone(addressBook, temp, -1);

        if (valid == 0)
        {
            printf("Invalid or duplicate phone number, Try again.\n");
        }

    } while (valid == 0);

    strcpy(addressBook->contacts[count].phone, temp);

    do
    {
        printf("Enter the email id: ");
        scanf("%49s", temp);

        valid = validateEmail(addressBook, temp, -1);

        if (valid == 0)
        {
            printf("Invalid or duplicate email, Try again.\n");
        }

    } while (valid == 0);

    strcpy(addressBook->contacts[count].email, temp);

    addressBook->contactCount++;

    printf("Contact created successfully.\n");
}

// SEARCH CONTACT

void searchContact(AddressBook *addressBook)
{
    int choice;
    int matched[MAX_CONTACTS];
    int found;
    char search[50];

    printf("\nSearch Contact:\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }

    if (choice == 1)
    {
        printf("Enter the name to search: ");
        scanf(" %49[^\n]", search);

        for (int i = 0; search[i] != '\0'; i++)
        {
            if (search[i] >= 'a' && search[i] <= 'z')
            {
                search[i] = search[i] - 32;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter the phone number: ");
        scanf("%49s", search);

        for (int i = 0; search[i] != '\0'; i++)
        {
            if (search[i] < '0' || search[i] > '9')
            {
                printf("Invalid phone number.\n");
                return;
            }
        }
    }
    else if (choice == 3)
    {
        printf("Enter the email to search: ");
        scanf("%49s", search);
    }

    found = findContact(addressBook, choice, search, matched);

    if (found == 0)
    {
        printf("No matching contacts found.\n");
    }
}

// EDIT CONTACT

void editContact(AddressBook *addressBook)
{
    int choice;
    int editChoice;
    int matched[MAX_CONTACTS];
    int found;
    int sno;
    int index;
    int valid;
    char search[50];
    char temp[50];

    printf("\nSearch Contact to Edit:\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }

    if (choice == 1)
    {
        printf("Enter the name to search for editing: ");
        scanf(" %49[^\n]", search);

        for (int i = 0; search[i] != '\0'; i++)
        {
            if (search[i] >= 'a' && search[i] <= 'z')
            {
                search[i] = search[i] - 32;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter the phone number to search for editing: ");
        scanf("%49s", search);

        for (int i = 0; search[i] != '\0'; i++)
        {
            if (search[i] < '0' || search[i] > '9')
            {
                printf("Invalid phone number.\n");
                return;
            }
        }
    }
    else if (choice == 3)
    {
        printf("Enter the email to search for editing: ");
        scanf("%49s", search);
    }

    found = findContact(addressBook, choice, search, matched);

    if (found == 0)
    {
        printf("No matching contacts found.\n");
        return;
    }

    printf("Enter the S.No of the contact to edit: ");
    scanf("%d", &sno);

    if (sno < 1 || sno > found)
    {
        printf("Invalid S.No.\n");
        return;
    }

    index = matched[sno - 1];

    printf("\nEdit Contact:\n");
    printf("1. Edit Name\n");
    printf("2. Edit Phone Number\n");
    printf("3. Edit Email\n");

    printf("Enter your choice: ");
    scanf("%d", &editChoice);

    switch (editChoice)
    {
    case 1:
    {
        printf("Enter the new name: ");
        scanf(" %49[^\n]", temp);

        for (int i = 0; temp[i] != '\0'; i++)
        {
            if (temp[i] >= 'a' && temp[i] <= 'z')
            {
                temp[i] = temp[i] - 32;
            }
        }

        strcpy(addressBook->contacts[index].name, temp);

        printf("Name updated successfully.\n");
        break;
    }

    case 2:
    {
        do
        {
            printf("Enter the new phone number: ");
            scanf("%49s", temp);

            valid = validatePhone(addressBook, temp, index);

            if (valid == 0)
            {
                printf("Invalid or duplicate phone number, Try again.\n");
            }

        } while (valid == 0);

        strcpy(addressBook->contacts[index].phone, temp);

        printf("Phone number updated successfully.\n");
        break;
    }

    case 3:
    {
        do
        {
            printf("Enter the new email: ");
            scanf("%49s", temp);

            valid = validateEmail(addressBook, temp, index);

            if (valid == 0)
            {
                printf("Invalid or duplicate email, Try again.\n");
            }

        } while (valid == 0);

        strcpy(addressBook->contacts[index].email, temp);

        printf("Email updated successfully.\n");
        break;
    }

    default:
        printf("Invalid choice.\n");
    }
}

// DELETE CONTACT

void deleteContact(AddressBook *addressBook)
{
    int choice;
    int matched[MAX_CONTACTS];
    int found;
    int sno;
    int index;
    char search[50];

    printf("\nSearch Contact to Delete:\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3)
    {
        printf("Invalid choice.\n");
        return;
    }

    if (choice == 1)
    {
        printf("Enter the name to search for deletion: ");
        scanf(" %49[^\n]", search);

        for (int i = 0; search[i] != '\0'; i++)
        {
            if (search[i] >= 'a' && search[i] <= 'z')
            {
                search[i] = search[i] - 32;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter the phone number to search for deletion: ");
        scanf("%49s", search);

        for (int i = 0; search[i] != '\0'; i++)
        {
            if (search[i] < '0' || search[i] > '9')
            {
                printf("Invalid phone number\n");
                return;
            }
        }
    }
    else if (choice == 3)
    {
        printf("Enter the email to search for deletion: ");
        scanf("%49s", search);
    }

    found = findContact(addressBook, choice, search, matched);

    if (found == 0)
    {
        printf("No matching contacts found.\n");
        return;
    }

    printf("Enter the S.No of the contact to delete: ");
    scanf("%d", &sno);

    if (sno < 1 || sno > found)
    {
        printf("Invalid S.No.\n");
        return;
    }

    index = matched[sno - 1];

    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf("Contact deleted successfully.\n");
}