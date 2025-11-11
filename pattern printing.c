#include <stdio.h>

// 1. Right-angled triangle with numbers
void rightAngleTriangle(int rows) {
    int i, j;
    printf("\n1) Right-Angled Triangle with Numbers:\n");
    for (i = 1; i <= rows; i++) {
        for (j = 1; j <= i; j++) {
            printf("%d ", j);
        }
        printf("\n");
    }
}

// 2. Diamond shape pyramid with numbers
void diamondWithNumbers(int rows) {
    int i, j, k, num;
    printf("\n2) Diamond Shape Pyramid with Numbers:\n");

    for (i = 1; i <= rows; i++) {
        for (j = i; j < rows; j++)
            printf("  ");

        num = 1;
        for (k = 1; k <= (2 * i - 1); k++) {
            printf("%d ", num);
            if (k < i)
                num++;
            else
                num--;
        }
        printf("\n");
    }

    for (i = rows - 1; i >= 1; i--) {
        for (j = rows; j > i; j--)
            printf("  ");

        num = 1;
        for (k = 1; k <= (2 * i - 1); k++) {
            printf("%d ", num);
            if (k < i)
                num++;
            else
                num--;
        }
        printf("\n");
    }
}

// 3. Pyramid with asterisks
void pyramidAsterisk(int rows) {
    int i, j, k;
    printf("\n3) Pyramid with Asterisk:\n");

    for (i = 1; i <= rows; i++) {
        for (j = i; j < rows; j++)
            printf("  ");
        for (k = 1; k <= (2 * i - 1); k++)
            printf("* ");
        printf("\n");
    }
}

// 4. Pyramid with alphabets
void pyramidAlphabet(int rows) {
    int i, j, k;
    char ch;
    printf("\n4) Pyramid with Alphabets:\n");

    for (i = 1; i <= rows; i++) {
        for (j = i; j < rows; j++)
            printf("  ");
        ch = 'A';
        for (k = 1; k <= (2 * i - 1); k++) {
            printf("%c ", ch);
            if (k < i)
                ch++;
            else
                ch--;
        }
        printf("\n");
    }
}

// Main function
int main() {
    int rows;

    printf("Enter the number of rows: ");
    scanf("%d", &rows);

    rightAngleTriangle(rows);
    diamondWithNumbers(rows);
    pyramidAsterisk(rows);
    pyramidAlphabet(rows);

    return 0;
}