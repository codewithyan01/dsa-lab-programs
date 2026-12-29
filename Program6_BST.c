#include <stdio.h>
#include <stdlib.h>

struct BST {
    int data;
    struct BST *left, *right;
};

struct BST* insert(struct BST* root, int key) {
    if (root == NULL) {
        struct BST* newnode;
        newnode = (struct BST*)malloc(sizeof(struct BST));
        newnode->data = key;
        newnode->left = NULL;
        newnode->right = NULL;
        return newnode;
    }
    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);
    return root;
}

void inorder(struct BST* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(struct BST* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct BST* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int search(struct BST* root, int key) {
    if (root == NULL)
        return 0;
    if (root->data == key)
        return 1;
    if (key < root->data)
        return search(root->left, key);
    else
        return search(root->right, key);
}

int main() {
    struct BST* root = NULL;
    int n, i, key, choice;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &key);
        root = insert(root, key);
    }
    while (1) {
        printf("\n1. Inorder\n2. Preorder\n3. Postorder\n4. Search\n5. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Inorder traversal: ");
                inorder(root);
                break;
            case 2:
                printf("Preorder traversal: ");
                preorder(root);
                break;
            case 3:
                printf("Postorder traversal: ");
                postorder(root);
                break;
            case 4:
                printf("Enter key to search: ");
                scanf("%d", &key);
                if (search(root, key))
                    printf("Key found");
                else
                    printf("Key not found");
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid Choice");
        }
    }
    return 0;
}
