/*
 Program for Sorting Product Prices in an Online Store using Bubble Sort, Selection
 Sort, and Insertion Sort in C.
*/
#include <stdio.h>
#define MAX 100

void inputPrices(float prices[], int *n) {
    int i;
    printf("Enter number of products: ");
    scanf("%d", n);

    for (i = 0; i < *n; i++) {
        printf("Enter price of product %d: ", i + 1);
        scanf("%f", &prices[i]);
    }
}

void displayPrices(float prices[], int n) {
    int i;
    printf("Prices: ");
    for (i = 0; i < n; i++) {
        printf("%.2f ", prices[i]);
    }
    printf("\n");
}

void bubbleSort(float prices[], int n) {
    int i, j;
    float temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (prices[j] > prices[j + 1]) {
                temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }
}

void selectionSort(float prices[], int n) {
    int i, j, minIndex;
    float temp;
    for (i = 0; i < n - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < n; j++) {
            if (prices[j] < prices[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            temp = prices[i];
            prices[i] = prices[minIndex];
            prices[minIndex] = temp;
        }
    }
}

void insertionSort(float prices[], int n) {
    int i, j;
    float key;
    for (i = 1; i < n; i++) {
        key = prices[i];
        j = i - 1;
        while (j >= 0 && prices[j] > key) {
            prices[j + 1] = prices[j];
            j--;
        }
        prices[j + 1] = key;
    }
}

int main() {
    float prices[MAX];
    int n, choice;

    inputPrices(prices, &n);

    printf("\nChoose sorting technique:\n");
    printf("1. Bubble Sort\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        bubbleSort(prices, n);
        printf("\nPrices after Bubble Sort:\n");
    } else if (choice == 2) {
        selectionSort(prices, n);
        printf("\nPrices after Selection Sort:\n");
    } else if (choice == 3) {
        insertionSort(prices, n);
        printf("\nPrices after Insertion Sort:\n");
    } else {
        printf("Invalid choice.\n");
        return 1;
    }

    displayPrices(prices, n);

    return 0;
}