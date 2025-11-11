/*
 Program to Design a Service Window System where customers arrive and are served
 using Stack Operations (Push, Pop, Display) implemented with a Linked List in C.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure
struct Node {
    char name[50];
    struct Node* next;
};

struct Node* top = NULL;

// Push operation (customer arrives)
void push(char customer[]) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory not available!\n");
        return;
    }
    strcpy(newNode->name, customer);
    newNode->next = top;
    top = newNode;
    printf("Customer %s arrived at service window.\n", customer);
}

// Pop operation (customer served)
void pop() {
    if (top == NULL) {
        printf("No customers to serve!\n");
        return;
    }
    struct Node* temp = top;
    printf("Customer %s is being served.\n", top->name);
    top = top->next;
    free(temp);
}

// Display operation (show waiting list)
void display() {
    if (top == NULL) {
        printf("No customers waiting.\n");
        return;
    }
    printf("Current waiting customers:\n");
    struct Node* temp = top;
    while (temp != NULL) {
        printf("%s -> ", temp->name);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice;
    char name[50];

    do {
        printf("\n--- Service Window Menu ---\n");
        printf("1. Customer Arrives (Push)\n");
        printf("2. Serve Customer (Pop)\n");
        printf("3. Show Waiting List (Display)\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter customer name: ");
                scanf("%s", name);
                push(name);
                break;
            case 2:
                pop();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting Service Window System.\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}