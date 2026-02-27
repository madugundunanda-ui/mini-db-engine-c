#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[15];
    struct Contact* next;
};

struct Contact* head = NULL;
struct Contact* createContact(char name[], char phone[]) {
    struct Contact* newContact = (struct Contact*)malloc(sizeof(struct Contact));
    strcpy(newContact->name, name);
    strcpy(newContact->phone, phone);
    newContact->next = NULL;
    return newContact;
}

void addContact() {
    char name[50], phone[15];
    printf("Enter Name: ");
    scanf(" %[^\n]", name);
    printf("Enter Phone: ");
    scanf("%s", phone);

    struct Contact* newContact = createContact(name, phone);

    if (head == NULL) {
        head = newContact;
    } else {
        struct Contact* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newContact;
    }

    printf("Contact Added Successfully!\n");
}

void displayContacts() {
    if (head == NULL) {
        printf("No contacts available.\n");
        return;
    }

    struct Contact* temp = head;
    printf("\n--- Contact List ---\n");
    while (temp != NULL) {
        printf("Name: %s | Phone: %s\n", temp->name, temp->phone);
        temp = temp->next;
    }
}
void searchContact() {
    char name[50];
    printf("Enter Name to Search: ");
    scanf(" %[^\n]", name);

    struct Contact* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            printf("Contact Found!\n");
            printf("Name: %s | Phone: %s\n", temp->name, temp->phone);
            return;
        }
        temp = temp->next;
    }

    printf("Contact Not Found.\n");
}

void deleteContact() {
    char name[50];
    printf("Enter Name to Delete: ");
    scanf(" %[^\n]", name);

    struct Contact *temp = head, *prev = NULL;

    if (temp != NULL && strcmp(temp->name, name) == 0) {
        head = temp->next;
        free(temp);
        printf("Contact Deleted Successfully!\n");
        return;
    }

    while (temp != NULL && strcmp(temp->name, name) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Contact Not Found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Contact Deleted Successfully!\n");
}

void updateContact() {
    char name[50];
    printf("Enter Name to Update: ");
    scanf(" %[^\n]", name);

    struct Contact* temp = head;

    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            printf("Enter New Phone Number: ");
            scanf("%s", temp->phone);
            printf("Contact Updated Successfully!\n");
            return;
        }
        temp = temp->next;
    }

    printf("Contact Not Found.\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n==== Contact Management System ====\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Update Contact\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5: updateContact(); break;
            case 6: 
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}