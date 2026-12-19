#include <stdio.h>

#define MAX 20

int ht[MAX];
int m;

void insert(int key) {
    int index = key % m;
    for (int i = 0; i < m; i++) {
        int pos = (index + i) % m;
        if (ht[pos] == -1) {
            ht[pos] = key;
            if (i == 0) {
                printf("Inserted %d at index %d.\n", key, pos);
            } else {
                printf("Inserted %d at index %d after %d collision(s).\n", key, pos, i);
            }
            return;
        }
    }
    printf("Hash table is full!\n");
}

void search(int key) {
    int index = key % m;
    for (int i = 0; i < m; i++) {
        int pos = (index + i) % m;
        if (ht[pos] == -1) {
            printf("Key %d not found.\n", key);
            return;
        }
        if (ht[pos] == key) {
            printf("Key %d found at index %d.\n", key, pos);
            return;
        }
    }
    printf("Key %d not found.\n", key);
}

void display() {
    printf("Index\tEmployee Key\n");
    for (int i = 0; i < m; i++) {
        if (ht[i] != -1) {
            printf("%d\t%d\n", i, ht[i]);
        } else {
            printf("%d\t--\n", i);
        }
    }
}

int main() {
    int choice, key;

    printf("Enter hash table size (1-%d): ", MAX);
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        ht[i] = -1;
    }

    do {
        printf("\n1.Insert Key 2.Search Key 3.Display Table 4.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter 4-digit employee key: ");
                scanf("%d", &key);
                insert(key);
                break;
            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                search(key);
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
