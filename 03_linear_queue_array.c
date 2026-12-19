#include <stdio.h>

#define MAX 100

void insert(int queue[], int *rear, int capacity, int value) {
    if (*rear == capacity - 1) {
        printf("Queue overflow.\n");
        return;
    }
    queue[++(*rear)] = value;
    printf("Inserted %d into the queue.\n", value);
}

void delete_item(int queue[], int *front, int rear) {
    if (*front > rear) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Deleted %d from the queue.\n", queue[(*front)++]);
}

void display(const int queue[], int front, int rear) {
    if (front > rear) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue contents (front to rear): ");
    for (int i = front; i <= rear; ++i) {
        printf("%d%s", queue[i], i < rear ? " " : "\n");
    }
}

int main(void) {
    int queue[MAX];
    int front = 0, rear = -1;
    int capacity, choice, value;

    printf("Enter queue capacity (1-%d): ", MAX);
    if (scanf("%d", &capacity) != 1 || capacity < 1 || capacity > MAX) {
        printf("Invalid capacity.\n");
        return 1;
    }

    do {
        printf("\n--- Linear Queue Menu ---\n");
        printf("1. Insert\n2. Delete\n3. Display\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                printf("Enter integer: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input.\n");
                    return 1;
                }
                insert(queue, &rear, capacity, value);
                break;
            case 2:
                delete_item(queue, &front, rear);
                break;
            case 3:
                display(queue, front, rear);
                break;
            case 0:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}
