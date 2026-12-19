#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head1 = NULL;
struct node *head2 = NULL;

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

struct node *insert_end(struct node *head, int value) {
    struct node *newn = create_node(value);
    if (head == NULL) {
        return newn;
    }
    struct node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newn;
    return head;
}

struct node *create_list() {
    int n, value;
    struct node *head = NULL;
    printf("Number of nodes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Value %d: ", i + 1);
        scanf("%d", &value);
        head = insert_end(head, value);
    }
    return head;
}

void sort_list() {
    if (head1 == NULL) {
        printf("List is empty.\n");
        return;
    }
    int swapped;
    struct node *ptr;
    do {
        swapped = 0;
        ptr = head1;
        while (ptr->next != NULL) {
            if (ptr->data > ptr->next->data) {
                int temp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = temp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
    } while (swapped);
    printf("List sorted.\n");
}

void reverse_list() {
    struct node *prev = NULL, *curr = head1, *next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head1 = prev;
    printf("List reversed.\n");
}

void concat_lists() {
    if (head1 == NULL) {
        head1 = head2;
        head2 = NULL;
        return;
    }
    struct node *temp = head1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;
    head2 = NULL;
    printf("Lists concatenated.\n");
}

void display(struct node *head) {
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
    int choice;

    do {
        printf("\n1.Create List 2.Sort 3.Reverse 4.Concatenate 2nd List 5.Display 6.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                head1 = create_list();
                break;
            case 2:
                sort_list();
                break;
            case 3:
                reverse_list();
                break;
            case 4:
                printf("Enter second list:\n");
                head2 = create_list();
                concat_lists();
                break;
            case 5:
                display(head1);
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
