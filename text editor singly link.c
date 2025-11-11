#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

struct Node {
    char line[MAX_LEN];
    struct Node* next;
};

struct Node* head = NULL;

struct Node* createNode(char* text) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->line, text);
    newNode->next = NULL;
    return newNode;
}

void insertFront(char* text) {
    struct Node* newNode = createNode(text);
    newNode->next = head;
    head = newNode;
    printf("Inserted at front.\n");
}

void insertEnd(char* text) {
    struct Node* newNode = createNode(text);
    if (head == NULL) {
        head = newNode;
        printf("Inserted at end.\n");
        return;
    }
    struct Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    printf("Inserted at end.\n");
}

void insertMiddle(char* text, int position) {
    if (position <= 1) {
        insertFront(text);
        return;
    }
    struct Node* newNode = createNode(text);
    struct Node* temp = head;
    int i = 1;
    while (i < position - 1 && temp != NULL) {
        temp = temp->next;
        i++;
    }
    if (temp == NULL) {
        printf("Position out of range. Inserting at end.\n");
        insertEnd(text);
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
    printf("Inserted at position %d.\n", position);
}

void deleteFront() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = head;
    head = head->next;
    free(temp);
    printf("Deleted from front.\n");
}

void deleteEnd() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    if (head->next == NULL) {
        free(head);
        head = NULL;
        printf("Deleted from end.\n");
        return;
    }
    struct Node* temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;
    free(temp->next);
    temp->next = NULL;
    printf("Deleted from end.\n");
}

void deleteMiddle(int position) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    if (position <= 1) {
        deleteFront();
        return;
    }
    struct Node* temp = head;
    int i = 1;
    while (i < position - 1 && temp->next != NULL) {
        temp = temp->next;
        i++;
    }
    if (temp->next == NULL) {
        printf("Position out of range.\n");
        return;
    }
    struct Node* toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
    printf("Deleted line at position %d.\n", position);
}

void display() {
    if (head == NULL) {
        printf("Text is empty.\n");
        return;
    }
    struct Node* temp = head;
    int lineNo = 1;
    printf("\n--- Text Lines ---\n");
    while (temp != NULL) {
        printf("%d: %s\n", lineNo, temp->line);
        temp = temp->next;
        lineNo++;
    }
}

// Collect lines into array to display in reverse
void displayReverse() {
    if (head == NULL) {
        printf("Text is empty.\n");
        return;
    }

    struct Node* temp = head;
    char* lines[100];  // max 100 lines
    int count = 0;

    while (temp != NULL && count < 100) {
        lines[count++] = temp->line;
        temp = temp->next;
    }

    printf("\n--- Text in Reverse Order ---\n");
    while (count > 0) {
        printf("%d: %s\n", count, lines[count - 1]);
        count--;
    }
}

void reverseList() {
    struct Node* prev = NULL;
    struct Node* curr = head;
    struct Node* next = NULL;

    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    head = prev;
    printf("List reversed successfully.\n");
}

void menu() {
    printf("\n====== Text Editor Menu ======\n");
    printf("1. Insert Line at Front\n");
    printf("2. Insert Line at End\n");
    printf("3. Insert Line at Position\n");
    printf("4. Delete Line from Front\n");
    printf("5. Delete Line from End\n");
    printf("6. Delete Line at Position\n");
    printf("7. Display Text\n");
    printf("8. Display Text in Reverse\n");
    printf("9. Reverse the List\n");
    printf("10. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    int choice, pos;
    char text[MAX_LEN];

    while (1) {
        menu();
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:
                printf("Enter text: ");
                fgets(text, MAX_LEN, stdin);
                text[strcspn(text, "\n")] = '\0';
                insertFront(text);
                break;
            case 2:
                printf("Enter text: ");
                fgets(text, MAX_LEN, stdin);
                text[strcspn(text, "\n")] = '\0';
                insertEnd(text);
                break;
            case 3:
                printf("Enter position: ");
                scanf("%d", &pos);
                getchar();
                printf("Enter text: ");
                fgets(text, MAX_LEN, stdin);
                text[strcspn(text, "\n")] = '\0';
                insertMiddle(text, pos);
                break;
            case 4:
                deleteFront();
                break;
            case 5:
                deleteEnd();
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteMiddle(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                displayReverse();
                break;
            case 9:
                reverseList();
                break;
            case 10:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}