/*
Program for Searching Contacts in a Contact Manager App using Sequential Search
and Binary Search in C
*/

#include <stdio.h>
#include <string.h>
#define MAX 100

void inputContacts(char contacts[][50], int *n) {
    int i;
    printf("Enter number of contacts: ");
    scanf("%d", n);
    for (i = 0; i < *n; i++) {
        printf("Enter contact name %d: ", i + 1);
        scanf("%s", contacts[i]);
    }
}

void displayContacts(char contacts[][50], int n) {
    int i;
    printf("\nContact List:\n");
    for (i = 0; i < n; i++) {
        printf("%d. %s\n", i + 1, contacts[i]);
    }
}

int sequentialSearch(char contacts[][50], int n, char target[]) {
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(contacts[i], target) == 0)
            return i;
    }
    return -1;
}

void bubbleSort(char contacts[][50], int n) {
    int i, j;
    char temp[50];
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(contacts[j], contacts[j + 1]) > 0) {
                strcpy(temp, contacts[j]);
                strcpy(contacts[j], contacts[j + 1]);
                strcpy(contacts[j + 1], temp);
            }
        }
    }
}

int binarySearch(char contacts[][50], int n, char target[]) {
    int low = 0, high = n - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        int cmp = strcmp(contacts[mid], target);
        if (cmp == 0)
            return mid;
        else if (cmp < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main() {
    char contacts[MAX][50];
    int n, choice, index;
    char name[50];
    
    inputContacts(contacts, &n);
    
    printf("\nChoose search method:\n");
    printf("1. Sequential Search\n");
    printf("2. Binary Search (requires sorted list)\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    
    printf("Enter name to search: ");
    scanf("%s", name);
    
    if (choice == 1) {
        index = sequentialSearch(contacts, n, name);
        if (index != -1)
            printf("Contact '%s' found at position %d\n", name, index + 1);
        else
            printf("Contact '%s' not found\n", name);
    } else if (choice == 2) {
        bubbleSort(contacts, n);
        // Note: The text in the image says "Unsorted contact list" here,
        // which is likely a typo. It's displaying the sorted list.
        printf("Unsorted contact list:\n"); 
        displayContacts(contacts, n);
        index = binarySearch(contacts, n, name);
        if (index != -1)
            printf("Contact '%s' found at position %d (sorted list)\n", name, index + 1);
        else
            printf("Contact '%s' not found in sorted list\n", name);
    } else {
        printf("Invalid choice.\n");
    }
    
    return 0;
}