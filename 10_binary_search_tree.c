#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left;
    struct node *right;
};

struct node *root = NULL;

struct node *create_node(int value) {
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        exit(0);
    }
    temp->data = value;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

struct node *insert(struct node *ptr, int value) {
    if (ptr == NULL) {
        return create_node(value);
    }
    if (value < ptr->data) {
        ptr->left = insert(ptr->left, value);
    } else if (value > ptr->data) {
        ptr->right = insert(ptr->right, value);
    } else {
        printf("Duplicate key %d ignored.\n", value);
    }
    return ptr;
}

void inorder(struct node *ptr) {
    if (ptr != NULL) {
        inorder(ptr->left);
        printf("%d ", ptr->data);
        inorder(ptr->right);
    }
}

void preorder(struct node *ptr) {
    if (ptr != NULL) {
        printf("%d ", ptr->data);
        preorder(ptr->left);
        preorder(ptr->right);
    }
}

void postorder(struct node *ptr) {
    if (ptr != NULL) {
        postorder(ptr->left);
        postorder(ptr->right);
        printf("%d ", ptr->data);
    }
}

int main() {
    int choice, n, value;

    do {
        printf("\n1.Create BST 2.Insert Node 3.Display Traversals 4.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                root = NULL;
                printf("Number of nodes: ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("Value %d: ", i + 1);
                    scanf("%d", &value);
                    root = insert(root, value);
                }
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;
            case 3:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("Inorder: ");
                    inorder(root);
                    printf("\nPreorder: ");
                    preorder(root);
                    printf("\nPostorder: ");
                    postorder(root);
                    printf("\n");
                }
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
