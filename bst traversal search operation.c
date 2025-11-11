#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NAME_LEN 100
// Define structure for BST node
struct Node {
char name[NAME_LEN];
struct Node* left;
struct Node* right;
};
// Function to create a new node
struct Node* createNode(char* name) {
struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
strcpy(newNode->name, name);
newNode->left = NULL;
newNode->right = NULL;
return newNode;
}
// Insert a name into BST
struct Node* insert(struct Node* root, char* name) {
if (root == NULL) {
return createNode(name);
}
if (strcmp(name, root->name) < 0) {
root->left = insert(root->left, name);
} else if (strcmp(name, root->name) > 0) {
root->right = insert(root->right, name);
} else {
printf("Duplicate name not inserted: %s\n", name);
}
return root;
}
// Inorder traversal (Alphabetical order)
void inorder(struct Node* root) {
if (root != NULL) {
inorder(root->left);
printf("%s\n", root->name);
inorder(root->right);
}
}
// Preorder traversal
void preorder(struct Node* root) {
if (root != NULL) {
printf("%s\n", root->name);
preorder(root->left);
preorder(root->right);
}
}
// Postorder traversal
void postorder(struct Node* root) {
if (root != NULL) {
postorder(root->left);
postorder(root->right);
printf("%s\n", root->name);
}
}
// Search for a name
struct Node* search(struct Node* root, char* name) {
if (root == NULL || strcmp(root->name, name) == 0) {
return root;
}
if (strcmp(name, root->name) < 0) {
return search(root->left, name);
} else {
return search(root->right, name);
}
}
// Menu display
void menu() {
printf("\n===== Directory BST Menu =====\n");
printf("1. Insert Name\n");
printf("2. Display Inorder (Alphabetical)\n");
printf("3. Display Preorder\n");
printf("4. Display Postorder\n");
printf("5. Search Name\n");
printf("6. Exit\n");
printf("Enter your choice: ");
}
// Main function
int main() {
struct Node* root = NULL;
int choice;
char name[NAME_LEN];
struct Node* result;
while (1) {
menu();
scanf("%d", &choice);
getchar(); // clear newline
switch (choice) {
case 1:
printf("Enter name to insert: ");
fgets(name, NAME_LEN, stdin);
name[strcspn(name, "\n")] = '\0';
root = insert(root, name);
break;
case 2:
printf("\n--- Inorder (Sorted Directory) ---\n");
inorder(root);
break;
case 3:
printf("\n--- Preorder ---\n");
preorder(root);
break;
case 4:
printf("\n--- Postorder ---\n");
postorder(root);
break;
case 5:
printf("Enter name to search: ");
fgets(name, NAME_LEN, stdin);
name[strcspn(name, "\n")] = '\0';
result = search(root, name);
if (result != NULL) {
printf("Name '%s' found in directory.\n", name);
} else {
printf("Name '%s' NOT found.\n", name);
}
break;
case 6:
printf("Exiting program.\n");
exit(0);
default:
printf("Invalid choice! Try again.\n");
}
}
return 0;
}