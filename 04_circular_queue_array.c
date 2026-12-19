#include <stdio.h>

#define MAX 100

void insert(int queue[], int *rear, int *count, int capacity, int value) {
    if (*count == capacity) {
        printf("Queue overflow.\n");
        return;
    }
    *rear = (*rear + 1) % capacity;
    queue[*rear] = value;
    (*count)++;
    printf("Inserted %d into the circular queue.\n", value);
}

void delete_item(int queue[], int *front, int *count, int capacity) {
    if (*count == 0) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Deleted %d from the circular queue.\n", queue[*front]);
    *front = (*front + 1) % capacity;
    (*count)--;
}

void display(const int queue[], int front, int count, int capacity) {
    if (count == 0) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue contents (front to rear): ");
    for (int i = 0; i < count; ++i) {
        printf("%d%s", queue[(front + i) % capacity], i < count - 1 ? " " : "\n");
    }
}

int main(void) {
    int queue[MAX];
    int front = 0, rear = -1, count = 0;
    int capacity, choice, value;

    printf("Enter circular queue capacity (1-%d): ", MAX);
    if (scanf("%d", &capacity) != 1 || capacity < 1 || capacity > MAX) {
        printf("Invalid capacity.\n");
        return 1;
    }

    do {
        printf("\n--- Circular Queue Menu ---\n");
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
                insert(queue, &rear, &count, capacity, value);
                break;
            case 2:
                delete_item(queue, &front, &count, capacity);
                break;
            case 3:
                display(queue, front, count, capacity);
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
