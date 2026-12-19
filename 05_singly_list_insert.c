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

void insert_end(struct node **head, int value) {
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
        insert_end(&new_head, value);
    }

    clear_list(head);
    *head = new_head;
}

void insert_first(struct node **head, int value) {
    struct node *newn = create_node(value);
    newn->next = *head;
    *head = newn;
}

void insert_pos(struct node **head, int pos, int value) {
    if (pos < 1) {
        printf("Invalid position.\n");
        return;
    }
    if (pos == 1) {
        insert_first(head, value);
        return;
    }

    struct node *p = *head;
    for (int i = 1; p && i < pos - 1; ++i) {
        p = p->next;
    }
    if (!p) {
        printf("Invalid position.\n");
        return;
    }

    struct node *newn = create_node(value);
    newn->next = p->next;
    p->next = newn;
}

void display(const struct node *p) {
    if (!p) {
        printf("List is empty.\n");
        return;
    }
    printf("List contents: ");
    while (p) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

int main(void) {
    struct node *head = NULL;
    int choice, value, pos;

    do {
        printf("\n--- Singly Linked List (Insertion) ---\n");
        printf("1. Create\n2. Insert first\n3. Insert at position\n4. Insert end\n5. Display\n0. Exit\n");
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
                printf("Value: ");
                if (scanf("%d", &value) == 1) {
                    insert_first(&head, value);
                } else {
                    printf("Invalid input.\n");
                }
                break;
            case 3:
                printf("Value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input.\n");
                    break;
                }
                printf("1-based position: ");
                if (scanf("%d", &pos) == 1) {
                    insert_pos(&head, pos, value);
                } else {
                    printf("Invalid input.\n");
                }
                break;
            case 4:
                printf("Value: ");
                if (scanf("%d", &value) == 1) {
                    insert_end(&head, value);
                } else {
                    printf("Invalid input.\n");
                }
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
