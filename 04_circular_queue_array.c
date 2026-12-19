#include <stdio.h>

#define MAX 5

int cqueue[MAX];
int front = -1;
int rear = -1;

void enqueue(int value) {
    if (front == (rear + 1) % MAX) {
        printf("Circular Queue Overflow!\n");
        return;
    }
    if (front == -1) {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    cqueue[rear] = value;
    printf("%d inserted into circular queue.\n", value);
}

void dequeue() {
    if (front == -1) {
        printf("Circular Queue is empty.\n");
        return;
    }
    printf("Deleted element: %d\n", cqueue[front]);
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
}

void display() {
    int i;
    if (front == -1) {
        printf("Circular Queue is empty.\n");
        return;
    }
    printf("Circular Queue elements: ");
    for (i = front; i != rear; i = (i + 1) % MAX) {
        printf("%d ", cqueue[i]);
    }
    printf("%d\n", cqueue[i]);
}

int main() {
    int choice, value;

    do {
        printf("\n1.Insert 2.Delete 3.Display 4.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                enqueue(value);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
