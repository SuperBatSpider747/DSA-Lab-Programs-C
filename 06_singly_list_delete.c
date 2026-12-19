#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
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

void delete_first() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct node *temp = head;
    head = head->next;
    printf("Deleted %d from beginning.\n", temp->data);
    free(temp);
}

void delete_end() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    if (head->next == NULL) {
        printf("Deleted %d from end.\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    struct node *temp = head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    struct node *del = temp->next;
    temp->next = NULL;
    printf("Deleted %d from end.\n", del->data);
    free(del);
}

void delete_element(int key) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    if (head->data == key) {
        struct node *del = head;
        head = head->next;
        free(del);
        printf("Element %d deleted.\n", key);
        return;
    }
    struct node *temp = head;
    while (temp->next != NULL && temp->next->data != key) {
        temp = temp->next;
    }
    if (temp->next == NULL) {
        printf("Element %d not found.\n", key);
        return;
    }
    struct node *del = temp->next;
    temp->next = del->next;
    free(del);
    printf("Element %d deleted.\n", key);
}

void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct node *temp = head;
    printf("List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, key;

    do {
        printf("\n1.Create 2.Delete First 3.Delete Element 4.Delete Last 5.Display 6.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_list();
                break;
            case 2:
                delete_first();
                break;
            case 3:
                printf("Enter element to delete: ");
                scanf("%d", &key);
                delete_element(key);
                break;
            case 4:
                delete_end();
                break;
            case 5:
                display();
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 6);

    return 0;
}
