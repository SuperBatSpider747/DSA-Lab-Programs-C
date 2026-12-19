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

void push(struct node **top, int value) {
    struct node *newn = create_node(value);
    newn->next = *top;
    *top = newn;
    printf("Pushed %d.\n", value);
}

void pop(struct node **top) {
    if (!*top) {
        printf("Stack underflow.\n");
        return;
    }
    struct node *temp = *top;
    printf("Popped: %d\n", temp->data);
    *top = temp->next;
    free(temp);
}

void enqueue(struct node **front, struct node **rear, int value) {
    struct node *newn = create_node(value);
    if (!*rear) {
        *front = newn;
    } else {
        (*rear)->next = newn;
    }
    *rear = newn;
    printf("Inserted %d.\n", value);
}

void dequeue(struct node **front, struct node **rear) {
    if (!*front) {
        printf("Queue is empty.\n");
        return;
    }
    struct node *temp = *front;
    printf("Deleted: %d\n", temp->data);
    *front = temp->next;
    if (!*front) {
        *rear = NULL;
    }
    free(temp);
}

void display(const struct node *p, const char *label) {
    if (!p) {
        printf("%s is empty.\n", label);
        return;
    }
    printf("%s: ", label);
    while (p) {
        printf("%d%s", p->data, p->next ? " -> " : "\n");
        p = p->next;
    }
}

void clear_list(struct node **head) {
    while (*head) {
        struct node *temp = *head;
        *head = temp->next;
        free(temp);
    }
}

int main(void) {
    struct node *top = NULL;
    struct node *front = NULL;
    struct node *rear = NULL;
    int group, choice, value;

    do {
        printf("\n--- Stack & Queue using Singly Linked List ---\n");
        printf("1. Stack operations\n2. Queue operations\n0. Exit\n");
        printf("Select: ");
        if (scanf("%d", &group) != 1 || group == 0) {
            break;
        }
        if (group != 1 && group != 2) {
            printf("Invalid choice.\n");
            continue;
        }

        if (group == 1) {
            printf("Stack: 1. Push  2. Pop  3. Display\nChoice: ");
        } else {
            printf("Queue: 1. Insert  2. Delete  3. Display\nChoice: ");
        }

        if (scanf("%d", &choice) != 1) {
            break;
        }

        if (choice == 1) {
            printf("Value: ");
            if (scanf("%d", &value) != 1) {
                break;
            }
            if (group == 1) {
                push(&top, value);
            } else {
                enqueue(&front, &rear, value);
            }
        } else if (choice == 2) {
            if (group == 1) {
                pop(&top);
            } else {
                dequeue(&front, &rear);
            }
        } else if (choice == 3) {
            if (group == 1) {
                display(top, "Stack contents");
            } else {
                display(front, "Queue contents");
            }
        } else {
            printf("Invalid choice.\n");
        }
    } while (1);

    clear_list(&top);
    clear_list(&front);
    rear = NULL;
    return 0;
}
