/*
Programe in C to construct a Binary Search Tree (BST) and compute the height
of the tree and the depth of a given node.
*/

#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Create new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert into BST
struct Node* insert(struct Node* root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else if (data > root->data) {
        root->right = insert(root->right, data);
    }
    return root;
}

// Compute height of tree
int height(struct Node* root) {
    if (root == NULL) {
        return 0;
    }
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// Compute depth of a given node
int depth(struct Node* root, int key, int level) {
    if (root == NULL) {
        return -1;
    }
    if (root->data == key) {
        return level;
    }
    
    if (key < root->data) {
        return depth(root->left, key, level + 1);
    } else {
        return depth(root->right, key, level + 1);
    }
}

int main() {
    struct Node* root = NULL;
    int choice, val, key;
    do {
        printf("\n--- Binary Search Tree Menu ---\n");
        printf("1. Insert Node\n");
        printf("2. Compute Height of Tree\n");
        printf("3. Find Depth of a Node\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &val);
                root = insert(root, val);
                break;
            case 2:
                printf("Height of the tree: %d\n", height(root));
                break;
            case 3:
                printf("Enter node value to find depth: ");
                scanf("%d", &key);
                val = depth(root, key, 0);
                if (val == -1) {
                    printf("Node not found in the tree.\n");
                } else {
                    printf("Depth of node %d: %d\n", key, val);
                }
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);
    
    return 0;
}