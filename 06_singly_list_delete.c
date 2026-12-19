#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *create_node(int value) {
    struct node *newn = (struct node *)malloc(sizeof(struct node));
    if (!newn) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    newn->data = value;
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

void delete_first(struct node **head) {
    if (!*head) {
        printf("List is empty.\n");
        return;
    }
    struct node *temp = *head;
    *head = temp->next;
    free(temp);
    printf("First node deleted.\n");
}

void delete_value(struct node **head, int value) {
    struct node **p = head;
    while (*p && (*p)->data != value) {
        p = &(*p)->next;
    }
    if (!*p) {
        printf("Element %d not found.\n", value);
        return;
    }
    struct node *temp = *p;
    *p = temp->next;
    free(temp);
    printf("Element %d deleted.\n", value);
}

void delete_last(struct node **head) {
    if (!*head) {
        printf("List is empty.\n");
        return;
    }
    struct node **p = head;
    while ((*p)->next) {
        p = &(*p)->next;
    }
    free(*p);
    *p = NULL;
    printf("Last node deleted.\n");
}

void display(const struct node *p) {
    if (!p) {
        printf("List is empty.\n");
        return;
    }
    printf("List: ");
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

int main(void) {
    struct node *head = NULL;
    int choice, value;

    do {
        printf("\n--- Singly Linked List (Deletion) ---\n");
        printf("1. Create\n2. Delete first\n3. Delete specified element\n4. Delete last\n5. Display\n0. Exit\n");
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
                delete_first(&head);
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
                delete_last(&head);
                break;
            case 5:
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
