#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev;
    struct node *next;
};

struct node *create_node(int value) {
    struct node *newn = (struct node *)malloc(sizeof(struct node));
    if (!newn) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    newn->data = value;
    newn->prev = NULL;
    newn->next = NULL;
    return newn;
}

void clear_list(struct node **head) {
    while (*head) {
        struct node *temp = *head;
        *head = temp->next;
        free(temp);
    }
}

void append(struct node **head, int value) {
    struct node *newn = create_node(value);
    if (!*head) {
        *head = newn;
        return;
    }
    struct node *p = *head;
    while (p->next) {
        p = p->next;
    }
    p->next = newn;
    newn->prev = p;
}

void create_list(struct node **head) {
    int n, value;
    struct node *new_head = NULL;

    printf("Number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid input.\n");
        return;
    }

    for (int i = 0; i < n; ++i) {
        printf("Value %d: ", i + 1);
        if (scanf("%d", &value) != 1) {
            clear_list(&new_head);
            printf("Invalid input.\n");
            return;
        }
        append(&new_head, value);
    }

    clear_list(head);
    *head = new_head;
}

void insert_left(struct node **head, int target, int value) {
    struct node *p = *head;
    while (p && p->data != target) {
        p = p->next;
    }
    if (!p) {
        printf("Target node %d not found.\n", target);
        return;
    }

    struct node *newn = create_node(value);
    newn->next = p;
    newn->prev = p->prev;
    if (p->prev) {
        p->prev->next = newn;
    } else {
        *head = newn;
    }
    p->prev = newn;
    printf("Node %d inserted to the left of %d.\n", value, target);
}

void delete_value(struct node **head, int value) {
    struct node *p = *head;
    while (p && p->data != value) {
        p = p->next;
    }
    if (!p) {
        printf("Element %d not found.\n", value);
        return;
    }

    if (p->prev) {
        p->prev->next = p->next;
    } else {
        *head = p->next;
    }
    if (p->next) {
        p->next->prev = p->prev;
    }
    free(p);
    printf("Node %d deleted.\n", value);
}

void display(const struct node *p) {
    if (!p) {
        printf("List is empty.\n");
        return;
    }
    printf("List: ");
    while (p) {
        printf("%d", p->data);
        p = p->next;
        if (p) {
            printf(" <-> ");
        }
    }
    printf(" -> NULL\n");
}

int main(void) {
    struct node *head = NULL;
    int choice, target, value;

    do {
        printf("\n--- Doubly Linked List ---\n");
        printf("1. Create\n2. Insert left of value\n3. Delete by value\n4. Display\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch (choice) {
            case 1:
                create_list(&head);
                break;
            case 2:
                printf("Target value: ");
                if (scanf("%d", &target) != 1) {
                    printf("Invalid input.\n");
                    break;
                }
                printf("New value: ");
                if (scanf("%d", &value) == 1) {
                    insert_left(&head, target, value);
                } else {
                    printf("Invalid input.\n");
                }
                break;
            case 3:
                printf("Value to delete: ");
                if (scanf("%d", &value) == 1) {
                    delete_value(&head, value);
                } else {
                    printf("Invalid input.\n");
                }
                break;
            case 4:
                display(head);
                break;
            case 0:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);

    clear_list(&head);
    return 0;
}
