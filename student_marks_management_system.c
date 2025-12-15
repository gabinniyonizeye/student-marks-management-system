#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float marks;
    struct Student *next;
};

struct Student *head = NULL;

// Function prototypes
void insertRecord();
void displayRecords();
void searchRecord();
void deleteRecord();
void sortDescending();
void updateRecord();

// Insert at end
void insertRecord() {
    struct Student *newNode = (struct Student*)malloc(sizeof(struct Student));
    printf("Enter ID: ");
    scanf("%d", &newNode->id);
    printf("Enter Name: ");
    scanf("%s", newNode->name);
    printf("Enter Marks: ");
    scanf("%f", &newNode->marks);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct Student *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("Record Inserted Successfully\n");
}

// Display all
void displayRecords() {
    if (head == NULL) {
        printf("No records available.\n");
        return;
    }

    struct Student *temp = head;
    printf("\nID\tName\tMarks\n");
    printf("-------------------------------\n");
    while (temp != NULL) {
        printf("%d\t%s\t%.2f\n", temp->id, temp->name, temp->marks);
        temp = temp->next;
    }
}

// Search by ID
void searchRecord() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    int id;
    printf("Enter ID to Search: ");
    scanf("%d", &id);

    struct Student *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("Record Found:\n");
            printf("ID: %d\nName: %s\nMarks: %.2f\n",
                   temp->id, temp->name, temp->marks);
            return;
        }
        temp = temp->next;
    }
    printf("Record Not Found\n");
}

// Delete by ID
void deleteRecord() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    int id;
    printf("Enter ID to Delete: ");
    scanf("%d", &id);

    struct Student *temp = head, *prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL) head = temp->next;
            else prev->next = temp->next;

            free(temp);
            printf("Record Deleted Successfully\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("ID Not Found\n");
}

// Sort descending by Marks
void sortDescending() {
    if (head == NULL || head->next == NULL)
        return;

    struct Student *i, *j;
    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->marks < j->marks) {
                // Swap values (not nodes)
                int tempID = i->id;
                float tempMarks = i->marks;
                char tempName[50];
                strcpy(tempName, i->name);

                i->id = j->id;
                i->marks = j->marks;
                strcpy(i->name, j->name);

                j->id = tempID;
                j->marks = tempMarks;
                strcpy(j->name, tempName);
            }
        }
    }
    printf("Sorted Successfully (High → Low)\n");
}

// Update Record
void updateRecord() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    int id;
    printf("Enter ID to Update: ");
    scanf("%d", &id);

    struct Student *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter New Name: ");
            scanf("%s", temp->name);
            printf("Enter New Marks: ");
            scanf("%f", &temp->marks);
            printf("Record Updated Successfully\n");
            return;
        }
        temp = temp->next;
    }

    printf("ID Not Found\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n========== Student Marks Management ==========\n");
        printf("1. Insert Record\n");
        printf("2. Display Records\n");
        printf("3. Search by ID\n");
        printf("4. Delete by ID\n");
        printf("5. Sort by Marks (High → Low)\n");
        printf("6. Update Record\n");
        printf("7. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insertRecord(); break;
            case 2: displayRecords(); break;
            case 3: searchRecord(); break;
            case 4: deleteRecord(); break;
            case 5: sortDescending(); break;
            case 6: updateRecord(); break;
            case 7: exit(0);
            default: printf("Invalid Choice\n");
        }
    }

    return 0;
}
