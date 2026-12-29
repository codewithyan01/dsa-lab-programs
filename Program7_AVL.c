#include <stdio.h>
#include <stdlib.h>

struct avl {
    int data;
    struct avl *left;
    struct avl *right;
    int height;
};
typedef struct avl node;

int max(int a, int b) {
    return (a > b ? a : b);
}

int getHeight(node *n) {
    if (n == NULL)
        return 0;
    return n->height;
}

node *createNode(int key) {
    node *n = (node *)malloc(sizeof(node));
    n->data = key;
    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    return n;
}

int getBalanceFactor(node *n) {
    if (n == NULL)
        return 0;
    return (getHeight(n->left) - getHeight(n->right));
}

/* LL case: right rotation */
node *LL_Rotate(node *y) {
    node *x = y->left;
    node *t2 = x->right;
    x->right = y;
    y->left = t2;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

/* RR case: left rotation */
node *RR_Rotate(node *x) {
    node *y = x->right;
    node *t2 = y->left;
    y->left = x;
    x->right = t2;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}

node *insert(node *root, int key) {
    int bf;
    if (root == NULL)
        return createNode(key);
    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);
    else
        return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    bf = getBalanceFactor(root);

    if (bf > 1 && key < root->left->data)
        return LL_Rotate(root);
    if (bf < -1 && key > root->right->data)
        return RR_Rotate(root);
    if (bf > 1 && key > root->left->data) {
        root->left = RR_Rotate(root->left);
        return LL_Rotate(root);
    }
    if (bf < -1 && key < root->right->data) {
        root->right = LL_Rotate(root->right);
        return RR_Rotate(root);
    }
    return root;
}

void printTree(node *root, int space, int n) {
    int i;
    if (root == NULL)
        return;
    space += n;
    printTree(root->right, space, n);
    printf("\n");
    for (i = n; i < space; i++)
        printf(" ");
    printf("%d\n", root->data);
    printTree(root->left, space, n);
}

int main() {
    node *root = NULL;
    int n, i, key;
    printf("Enter the number of nodes (n): ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter key %d: ", i + 1);
        scanf("%d", &key);
        root = insert(root, key);
    }
    printf("\nAVL Tree Structure (Sideways): \n");
    printTree(root, 0, n);
    return 0;
}
