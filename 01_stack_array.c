#include <stdio.h>

#define MAX 100

void push(int stack[], int *top, int capacity, int value) {
    if (*top == capacity - 1) {
        printf("Stack overflow.\n");
        return;
    }
    stack[++(*top)] = value;
    printf("Pushed %d onto the stack.\n", value);
}

void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack underflow.\n");
        return;
    }
    printf("Popped %d from the stack.\n", stack[(*top)--]);
}

void display(const int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack contents (top to bottom): ");
    for (int i = top; i >= 0; --i) {
        printf("%d%s", stack[i], i > 0 ? " " : "\n");
    }
}

int main(void) {
    int stack[MAX];
    int top = -1;
    int capacity, choice, value;

    printf("Enter stack capacity (1-%d): ", MAX);
    if (scanf("%d", &capacity) != 1 || capacity < 1 || capacity > MAX) {
        printf("Invalid capacity.\n");
        return 1;
    }

    do {
        printf("\n--- Stack Menu ---\n");
        printf("1. Push\n2. Pop\n3. Display\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) != 1) {
                    printf("Invalid input.\n");
                    return 1;
                }
                push(stack, &top, capacity, value);
                break;
            case 2:
                pop(stack, &top);
                break;
            case 3:
                display(stack, top);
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
