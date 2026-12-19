#include <stdio.h>

#define MAX 50

void bfs(int adj[MAX][MAX], int n, int src) {
    int visited[MAX] = {0};
    int queue[MAX];
    int front = 0, rear = 0;

    visited[src] = 1;
    queue[rear++] = src;

    printf("BFS traversal: ");
    while (front < rear) {
        int vertex = queue[front++];
        printf("%d ", vertex);
        for (int i = 0; i < n; ++i) {
            if (adj[vertex][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

int main(void) {
    int adj[MAX][MAX] = {0};
    int n, src;

    printf("Number of vertices (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid vertex count.\n");
        return 1;
    }

    printf("Enter %d x %d adjacency matrix (0 or 1):\n", n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (scanf("%d", &adj[i][j]) != 1 || (adj[i][j] != 0 && adj[i][j] != 1)) {
                printf("Invalid matrix input.\n");
                return 1;
            }
        }
    }

    printf("Start vertex (0-%d): ", n - 1);
    if (scanf("%d", &src) != 1 || src < 0 || src >= n) {
        printf("Invalid start vertex.\n");
        return 1;
    }

    bfs(adj, n, src);
    return 0;
}
