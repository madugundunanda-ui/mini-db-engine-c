#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

// Record structure
typedef struct Record {
    int id;
    char name[50];
    float cgpa;
    struct Record* next;       // Linked list pointer
    struct Record* hashNext;   // Hash chain pointer
} Record;

Record* head = NULL;
Record* hashTable[TABLE_SIZE];

// Hash Function
int hashFunction(int id) {
    return id % TABLE_SIZE;
}

// Create Record
Record* createRecord(int id, char name[], float cgpa) {
    Record* newRec = (Record*)malloc(sizeof(Record));
    newRec->id = id;
    strcpy(newRec->name, name);
    newRec->cgpa = cgpa;
    newRec->next = NULL;
    newRec->hashNext = NULL;
    return newRec;
}

// Insert Record
void insertRecord(int id, char name[], float cgpa) {
    Record* newRec = createRecord(id, name, cgpa);

    // Insert into linked list
    newRec->next = head;
    head = newRec;

    // Insert into hash table
    int index = hashFunction(id);
    newRec->hashNext = hashTable[index];
    hashTable[index] = newRec;

    printf("Record Inserted Successfully.\n");
}

// Search Record (O(1) average)
void searchRecord(int id) {
    int index = hashFunction(id);
    Record* temp = hashTable[index];

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Record Found:\n");
            printf("ID: %d | Name: %s | CGPA: %.2f\n",
                   temp->id, temp->name, temp->cgpa);
            return;
        }
        temp = temp->hashNext;
    }

    printf("Record Not Found.\n");
}

// Delete Record
void deleteRecord(int id) {
    int index = hashFunction(id);
    Record* temp = hashTable[index];
    Record* prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->hashNext;
    }

    if (temp == NULL) {
        printf("Record Not Found.\n");
        return;
    }

    // Remove from hash table
    if (prev == NULL)
        hashTable[index] = temp->hashNext;
    else
        prev->hashNext = temp->hashNext;

    // Remove from linked list
    Record* curr = head;
    Record* prevList = NULL;

    while (curr != NULL && curr->id != id) {
        prevList = curr;
        curr = curr->next;
    }

    if (curr != NULL) {
        if (prevList == NULL)
            head = curr->next;
        else
            prevList->next = curr->next;
    }

    free(temp);
    printf("Record Deleted Successfully.\n");
}

// Display All Records
void displayRecords() {
    Record* temp = head;

    if (temp == NULL) {
        printf("Database Empty.\n");
        return;
    }

    printf("\n--- All Records ---\n");
    while (temp != NULL) {
        printf("ID: %d | Name: %s | CGPA: %.2f\n",
               temp->id, temp->name, temp->cgpa);
        temp = temp->next;
    }
}

// Main
int main() {
    int choice, id;
    char name[50];
    float cgpa;

    while (1) {
        printf("\n=== Mini In-Memory Database ===\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter ID Name CGPA: ");
                scanf("%d %s %f", &id, name, &cgpa);
                insertRecord(id, name, cgpa);
                break;

            case 2:
                printf("Enter ID to Search: ");
                scanf("%d", &id);
                searchRecord(id);
                break;

            case 3:
                printf("Enter ID to Delete: ");
                scanf("%d", &id);
                deleteRecord(id);
                break;

            case 4:
                displayRecords();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid Choice.\n");
        }
    }

    return 0;
}