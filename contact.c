#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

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


void initialize(AddressBook *addressBook)
{
    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    //   saveContactsToFile(addressBook); Save contacts to file
}

void createContact(AddressBook *addressBook)
{
    char temp[20];
    int valid;
    int duplicate;
    int count = addressBook->contactCount;

    printf("Enter the name: ");
    scanf(" %[^\n]", addressBook->contacts[count].name);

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
        valid = 1;
        duplicate = 0;

        printf("Enter the phone no: ");
        scanf("%s", temp);

        if (strlen(temp) == 10)
        {
            if (temp[0] >= '6' && temp[0] <= '9')
            {
                for (int i = 0; temp[i] != '\0'; i++)
                {
                    if (temp[i] >= '0' && temp[i] <= '9')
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

        if (valid == 0)
        {
            printf("Invalid phone number, Try again.\n");
        }
        else
        {
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                int res = strcmp(addressBook->contacts[i].phone, temp);

                if (res == 0)
                {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate == 1)
            {
                printf("Phone number already exists, Enter again\n");
            }
        }

    } while (valid == 0 || duplicate == 1);

    strcpy(addressBook->contacts[count].phone, temp);

    char email[50];
    int duplic;

    do
    {
        valid = 1;
        duplic = 0;

        printf("Enter the email id: ");
        scanf("%s", email);

        char *at = strchr(email, '@');

        if ((email[0] >= 'a' && email[0] <= 'z') &&
            at != NULL &&
            at[1] != '\0' &&
            at[1] != '.' &&
            strstr(at, ".com") != NULL &&
            strstr(at, ".com")[4] == '\0')
        {
            valid = 1;
        }
        else
        {
            valid = 0;
            printf("Invalid email, Try again\n");
        }

        if (valid == 1)
        {
            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strcmp(addressBook->contacts[i].email, email) == 0)
                {
                    duplic = 1;
                    printf("Email already exists, Try again.\n");
                    break;
                }
            }
        }

    } while (valid == 0 || duplic == 1);

    strcpy(addressBook->contacts[count].email, email);

    addressBook->contactCount++;
}


void searchContact(AddressBook *addressBook)
{
    int choice;
    char search[50];

    printf("\nSearch Contact:\n");
    printf("1. Search by Name\n");
    printf("2. Search by Phone Number\n");
    printf("3. Search by Email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
        {
            printf("Enter the name to search: ");
            scanf(" %[^\n]", search);

            for (int i = 0; search[i] != '\0'; i++)
            {
                if (search[i] >= 'a' && search[i] <= 'z')
                {
                    search[i] = search[i] - 32;
                }
            }

            int found = 0;

            printf("\n\t\tSEARCH RESULTS\n");
            printf("============================================================\n");
            printf("%-5s %-16s %-15s %-25s\n",
                   "S.No", "NAME", "PHONE", "EMAIL");
            printf("------------------------------------------------------------\n");

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strstr(addressBook->contacts[i].name, search) != NULL)
                {
                    printf("%-5d %-16s %-15s %-25s\n",
                           i+1,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                           found++;
                }
            }

            printf("------------------------------------------------------------\n");
            printf("\n\t\t%d CONTACTS FOUND\n", found);
            printf("============================================================\n");

            break;
        }

        case 2:
        {
            printf("Enter the phone number: ");
            scanf("%s", search);

            int valid = 1;

            if (search[0] == '\0')
            {
                valid = 0;
            }

            for (int i = 0; search[i] != '\0'; i++)
            {
                if (search[i] >= '0' && search[i] <= '9')
                {
                    valid = 1;
                }
                else
                {
                    valid = 0;
                    break;
                }
            }

            if (valid == 1)
            {
                int found = 0;

                printf("\n\t\tSEARCH RESULTS\n");
                printf("============================================================\n");
                printf("%-5s %-16s %-15s %-25s\n",
                       "S.No", "NAME", "PHONE", "EMAIL");
                printf("------------------------------------------------------------\n");

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strstr(addressBook->contacts[i].phone, search) != NULL)
                    {
                        printf("%-5d %-16s %-15s %-25s\n",
                               i+1,
                               addressBook->contacts[i].name,
                               addressBook->contacts[i].phone,
                               addressBook->contacts[i].email);
                               found++;
                    }
                }

                printf("------------------------------------------------------------\n");
                printf("\n\t\t%d CONTACTS FOUND\n", found);
                printf("============================================================\n");
            }
            else
            {
                printf("Invalid phone number\n");
            }

            break;
        }

        case 3:
        {
            printf("Enter the email to search: ");
            scanf("%s", search);

            char *at = strchr(search, '@');

            int valid = 1;

            if ((search[0] >= 'a' && search[0] <= 'z') &&
                at != NULL &&
                at[1] != '\0' &&
                at[1] != '.' &&
                strstr(at, ".com") != NULL &&
                strstr(at, ".com")[4] == '\0')
            {
                valid = 1;
            }
            else
            {
                valid = 0;
            }

            if (valid == 1)
            {
                int found = 0;

                printf("\n\t\tSEARCH RESULTS\n");
                printf("============================================================\n");
                printf("%-5s %-16s %-15s %-25s\n",
                       "S.No", "NAME", "PHONE", "EMAIL");
                printf("------------------------------------------------------------\n");

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strstr(addressBook->contacts[i].email, search) != NULL)
                    {
                        printf("%-5d %-16s %-15s %-25s\n",
                               i + 1,
                               addressBook->contacts[i].name,
                               addressBook->contacts[i].phone,
                               addressBook->contacts[i].email);

                               found++;
                    }
                }

                printf("------------------------------------------------------------\n");
                printf("\n\t\t%d CONTACTS FOUND\n", found);
                printf("============================================================\n");
            }
            else
            {
                printf("Invalid email\n");
            }

            break;
        }

        default:
        {
            printf("Invalid choice\n");
        }
    }
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
}
