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

struct node *create_list(void) {
    int n, value;
    struct node *head = NULL;
    struct node **tail = &head;

    printf("Number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid input.\n");
        return NULL;
    }

    for (int i = 0; i < n; ++i) {
        printf("Value %d: ", i + 1);
        if (scanf("%d", &value) != 1) {
            clear_list(&head);
            printf("Invalid input.\n");
            return NULL;
        }
        *tail = create_node(value);
        tail = &(*tail)->next;
    }

    return head;
}

void sort_list(struct node *head) {
    if (!head) {
        printf("List is empty.\n");
        return;
    }

    int swapped;
    do {
        struct node *p = head;
        swapped = 0;
        while (p->next) {
            if (p->data > p->next->data) {
                int temp = p->data;
                p->data = p->next->data;
                p->next->data = temp;
                swapped = 1;
            }
            p = p->next;
        }
    } while (swapped);

    printf("List sorted.\n");
}

void reverse_list(struct node **head) {
    struct node *prev = NULL;
    struct node *curr = *head;

    while (curr) {
        struct node *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    *head = prev;
    printf("List reversed.\n");
}

void concatenate(struct node **head, struct node *second) {
    if (!*head) {
        *head = second;
        return;
    }
    struct node *p = *head;
    while (p->next) {
        p = p->next;
    }
    p->next = second;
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
    struct node *list = NULL;
    int choice;

    do {
        printf("\n--- Singly Linked List (Sort, Reverse, Concatenate) ---\n");
        printf("1. Create/replace list\n2. Sort\n3. Reverse\n4. Concatenate second list\n5. Display\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch (choice) {
            case 1:
                clear_list(&list);
                list = create_list();
                break;
            case 2:
                sort_list(list);
                break;
            case 3:
                reverse_list(&list);
                break;
            case 4: {
                printf("Enter second list:\n");
                struct node *second = create_list();
                concatenate(&list, second);
                printf("Lists concatenated.\n");
                break;
            }
            case 5:
                display(list);
                break;
            case 0:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);

    clear_list(&list);
    return 0;
}
