#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* head = NULL;

// Insert a new node at the left (beginning)
void insertLeft(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL) {
        head->prev = newNode;
    }
    head = newNode;
    printf("Inserted %d at the left.\n", value);
}

// Delete a node at a specified 1-based position
void deleteAtPosition(int pos) {
    if (head == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    if (pos < 1) {
        printf("Invalid position! Position must be >= 1.\n");
        return;
    }

    struct Node* temp = head;

    // Traverse to the target position
    for (int i = 1; temp != NULL && i < pos; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Position %d is out of bounds.\n", pos);
        return;
    }

    // If deleting the head node
    if (temp == head) {
        head = temp->next;
    }

    // Update next node's prev pointer if not deleting the last node
    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    // Update previous node's next pointer if not deleting the first node
    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }

    printf("Deleted %d from position %d.\n", temp->data, pos);
    free(temp);
}

// Display the doubly linked list from left to right
void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Doubly Linked List: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, value, pos;

    while (1) {
        printf("\n--- Doubly Linked List Menu ---\n");
        printf("1. Insert at Left (Beginning)\n");
        printf("2. Delete at Specified Position\n");
        printf("3. Display List\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insertLeft(value);
                break;
            case 2:
                printf("Enter position to delete (1-based): ");
                scanf("%d", &pos);
                deleteAtPosition(pos);
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
