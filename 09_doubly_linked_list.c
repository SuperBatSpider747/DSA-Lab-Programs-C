#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head = NULL;

struct node *create_node(int value) {
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        exit(0);
    }
    temp->data = value;
    temp->prev = NULL;
    temp->next = NULL;
    return temp;
}

void insert_end(int value) {
    struct node *newn = create_node(value);
    if (head == NULL) {
        head = newn;
        return;
    }
    struct node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newn;
    newn->prev = temp;
}

void create_list() {
    int n, value;
    head = NULL;
    printf("Number of nodes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Value %d: ", i + 1);
        scanf("%d", &value);
        insert_end(value);
    }
}

void insert_left(int target, int value) {
    struct node *temp = head;
    while (temp != NULL && temp->data != target) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Target %d not found.\n", target);
        return;
    }
    struct node *newn = create_node(value);
    newn->next = temp;
    newn->prev = temp->prev;
    if (temp->prev != NULL) {
        temp->prev->next = newn;
    } else {
        head = newn;
    }
    temp->prev = newn;
    printf("%d inserted to left of %d.\n", value, target);
}

void delete_value(int key) {
    struct node *temp = head;
    while (temp != NULL && temp->data != key) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Element %d not found.\n", key);
        return;
    }
    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    } else {
        head = temp->next;
    }
    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }
    free(temp);
    printf("Node %d deleted.\n", key);
}

void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct node *temp = head;
    printf("List: ");
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL) {
            printf(" <-> ");
        }
        temp = temp->next;
    }
    printf(" -> NULL\n");
}

int main() {
    int choice, target, value;

    do {
        printf("\n1.Create 2.Insert Left 3.Delete Value 4.Display 5.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_list();
                break;
            case 2:
                printf("Target value: ");
                scanf("%d", &target);
                printf("New value: ");
                scanf("%d", &value);
                insert_left(target, value);
                break;
            case 3:
                printf("Value to delete: ");
                scanf("%d", &value);
                delete_value(value);
                break;
            case 4:
                display();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
