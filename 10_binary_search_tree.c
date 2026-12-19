#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left;
    struct node *right;
};

struct node *insert(struct node *root, int value) {
    if (!root) {
        root = (struct node *)malloc(sizeof(struct node));
        if (!root) {
            printf("Memory allocation failed.\n");
            exit(EXIT_FAILURE);
        }
        root->data = value;
        root->left = NULL;
        root->right = NULL;
    } else if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    } else {
        printf("Duplicate key %d ignored.\n", value);
    }
    return root;
}

void inorder(const struct node *root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(const struct node *root) {
    if (root) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(const struct node *root) {
    if (root) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

void clear_tree(struct node *root) {
    if (root) {
        clear_tree(root->left);
        clear_tree(root->right);
        free(root);
    }
}

void create_tree(struct node **root) {
    int n, value;
    printf("Number of keys: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid input.\n");
        return;
    }

    clear_tree(*root);
    *root = NULL;

    for (int i = 0; i < n; ++i) {
        printf("Key %d: ", i + 1);
        if (scanf("%d", &value) != 1) {
            printf("Invalid input.\n");
            return;
        }
        *root = insert(*root, value);
    }
}

void display_traversals(const struct node *root) {
    if (!root) {
        printf("Tree is empty.\n");
        return;
    }
    printf("In-order:   ");
    inorder(root);
    printf("\nPre-order:  ");
    preorder(root);
    printf("\nPost-order: ");
    postorder(root);
    printf("\n");
}

int main(void) {
    struct node *root = NULL;
    int choice;

    do {
        printf("\n--- Binary Search Tree ---\n");
        printf("1. Construct/replace BST\n2. Display traversals\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch (choice) {
            case 1:
                create_tree(&root);
                break;
            case 2:
                display_traversals(root);
                break;
            case 0:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);

    clear_tree(root);
    return 0;
}
