#include <stdio.h>

#define MAX 100

struct entry {
    int key;
    int occupied;
};

int hash_key(int key, int size) {
    return key % size;
}

int search_key(const struct entry table[MAX], int size, int key) {
    int home = hash_key(key, size);
    for (int probes = 0; probes < size; ++probes) {
        int index = (home + probes) % size;
        if (!table[index].occupied) {
            return -1;
        }
        if (table[index].key == key) {
            return index;
        }
    }
    return -1;
}

void insert_key(struct entry table[MAX], int size, int key) {
    if (key < 1000 || key > 9999) {
        printf("Key must be a four-digit integer (1000-9999).\n");
        return;
    }
    if (search_key(table, size, key) >= 0) {
        printf("Duplicate key; record not inserted.\n");
        return;
    }

    int home = hash_key(key, size);
    for (int probes = 0; probes < size; ++probes) {
        int index = (home + probes) % size;
        if (!table[index].occupied) {
            table[index].key = key;
            table[index].occupied = 1;
            printf("Inserted key %d at address %02d", key, index);
            if (probes > 0) {
                printf(" after %d collision(s)", probes);
            }
            printf(".\n");
            return;
        }
    }

    printf("Hash table overflow: no empty address.\n");
}

void display_table(const struct entry table[MAX], int size) {
    int any = 0;
    printf("Address  Employee key\n");
    for (int i = 0; i < size; ++i) {
        if (table[i].occupied) {
            printf("%02d       %d\n", i, table[i].key);
            any = 1;
        }
    }
    if (!any) {
        printf("Hash table is empty.\n");
    }
}

int main(void) {
    struct entry table[MAX] = {0};
    int size, choice, key;

    printf("Hash table size (1-%d): ", MAX);
    if (scanf("%d", &size) != 1 || size < 1 || size > MAX) {
        printf("Invalid table size.\n");
        return 1;
    }

    do {
        printf("\n--- Hashing (Linear Probing) ---\n");
        printf("1. Insert employee key\n2. Search key\n3. Display table\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Four-digit employee key: ");
                if (scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    return 1;
                }
                insert_key(table, size, key);
                break;
            case 2:
                printf("Four-digit employee key: ");
                if (scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    return 1;
                }
                {
                    int pos = search_key(table, size, key);
                    if (pos < 0) {
                        printf("Employee key %d not found.\n", key);
                    } else {
                        printf("Key %d found at address %02d.\n", key, pos);
                    }
                }
                break;
            case 3:
                display_table(table, size);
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
