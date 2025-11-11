#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int adjMatrix[MAX][MAX];
int visited[MAX];
int n; // number of buildings (vertices)

// Queue for BFS
int queue[MAX], front = -1, rear = -1;

void enqueue(int v) {
    if (rear == MAX - 1) {
        printf("Queue Overflow\n");
        return;
    }
    if (front == -1)
        front = 0;
    rear++;
    queue[rear] = v;
}

int dequeue() {
    int val;
    if (front == -1 || front > rear) {
        return -1;
    }
    val = queue[front];
    front++;
    return val;
}

void resetQueue() {
    front = rear = -1;
}

// BFS Implementation
void BFS(int start) {
    int i, v;
    for (i = 0; i < n; i++)
        visited[i] = 0;

    resetQueue();
    enqueue(start);
    visited[start] = 1;

    printf("BFS Traversal starting from Building %d: ", start);
    while ((v = dequeue()) != -1) {
        printf("%d ", v);
        for (i = 0; i < n; i++) {
            if (adjMatrix[v][i] == 1 && visited[i] == 0) {
                enqueue(i);
                visited[i] = 1;
            }
        }
    }
    printf("\n");
}

// DFS Implementation (Recursive)
void DFS_Util(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++) {
        if (adjMatrix[v][i] == 1 && visited[i] == 0) {
            DFS_Util(i);
        }
    }
}

void DFS(int start) {
    int i;
    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("DFS Traversal starting from Building %d: ", start);
    DFS_Util(start);
    printf("\n");
}

// Input function for graph
void createGraph() {
    int i, j, val;

    printf("Enter number of buildings (vertices): ");
    while (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid input. Enter a number between 1 and %d: ", MAX);
        while (getchar() != '\n'); // clear input buffer
    }

    printf("\nEnter adjacency matrix (1 for path, 0 for no path):\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            while (1) {
                printf("Is there a path from building %d to building %d (1/0)? ", i, j);
                if (scanf("%d", &val) == 1 && (val == 0 || val == 1)) {
                    adjMatrix[i][j] = val;
                    break;
                } else {
                    printf("Invalid input. Please enter 0 or 1.\n");
                    while (getchar() != '\n'); // clear input buffer
                }
            }
        }
    }
}

void menu() {
    printf("\n===== Campus Navigation System =====\n");
    printf("1. Create Graph\n");
    printf("2. BFS Traversal\n");
    printf("3. DFS Traversal\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    int choice, start;

    while (1) {
        menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            while (getchar() != '\n'); // clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                createGraph();
                break;
            case 2:
                printf("Enter starting building for BFS (0 to %d): ", n - 1);
                scanf("%d", &start);
                if (start >= 0 && start < n)
                    BFS(start);
                else
                    printf("Invalid building index.\n");
                break;
            case 3:
                printf("Enter starting building for DFS (0 to %d): ", n - 1);
                scanf("%d", &start);
                if (start >= 0 && start < n)
                    DFS(start);
                else
                    printf("Invalid building index.\n");
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}