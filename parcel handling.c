#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Parcel {
    int id;
    char sender[50];
    char receiver[50];
};

struct Parcel stack[MAX];
int top = -1;

// Function to add parcel (push)
void push() {
    if (top == MAX - 1) {
        printf("Stack is full. Cannot add more parcels.\n");
        return;
    }

    struct Parcel p;
    printf("Enter Parcel ID: ");
    scanf("%d", &p.id);
    printf("Enter Sender Name: ");
    scanf(" %[^\n]", p.sender);
    printf("Enter Receiver Name: ");
    scanf(" %[^\n]", p.receiver);

    top++;
    stack[top] = p;
    printf("Parcel pushed successfully!\n");
}

// Function to remove parcel (pop)
void pop() {
    if (top == -1) {
        printf("Stack is empty. No parcel to remove.\n");
        return;
    }

    struct Parcel p = stack[top];
    top--;
    printf("Parcel with ID %d removed from the stack.\n", p.id);
}

// Function to display parcels
void display() {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }

    int i;
    printf("\n--- Parcel Stack (Top to Bottom) ---\n");
    for (i = top; i >= 0; i--) {
        printf("Parcel ID: %d\n", stack[i].id);
        printf("Sender: %s\n", stack[i].sender);
        printf("Receiver: %s\n\n", stack[i].receiver);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n====== Parcel Handling System ======\n");
        printf("1. Add Parcel (Push)\n");
        printf("2. Remove Parcel (Pop)\n");
        printf("3. Display Parcels\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: push(); break;
            case 2: pop(); break;
            case 3: display(); break;
            case 4: exit(0);
            default: printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

