#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *top = NULL;
struct node *front = NULL;
struct node *rear = NULL;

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

void push(int value) {
    struct node *newn = create_node(value);
    newn->next = top;
    top = newn;
    printf("%d pushed.\n", value);
}

void pop() {
    if (top == NULL) {
        printf("Stack Underflow!\n");
        return;
    }
    struct node *del = top;
    printf("Popped: %d\n", del->data);
    top = top->next;
    free(del);
}

void display_stack() {
    if (top == NULL) {
        printf("Stack is empty.\n");
        return;
    }
    struct node *temp = top;
    printf("Stack: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void enqueue(int value) {
    struct node *newn = create_node(value);
    if (front == NULL) {
        front = newn;
        rear = newn;
    } else {
        rear->next = newn;
        rear = newn;
    }
    printf("%d inserted.\n", value);
}

void dequeue() {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    struct node *del = front;
    printf("Deleted: %d\n", del->data);
    front = front->next;
    if (front == NULL) {
        rear = NULL;
    }
    free(del);
}

void display_queue() {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    struct node *temp = front;
    printf("Queue: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, value;

    do {
        printf("\n1.Push 2.Pop 3.Display Stack 4.Enqueue 5.Dequeue 6.Display Queue 7.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                push(value);
                break;
            case 2:
                pop();
                break;
            case 3:
                display_stack();
                break;
            case 4:
                printf("Enter value: ");
                scanf("%d", &value);
                enqueue(value);
                break;
            case 5:
                dequeue();
                break;
            case 6:
                display_queue();
                break;
            case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 7);

    return 0;
}
