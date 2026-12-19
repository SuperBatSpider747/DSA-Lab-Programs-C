#include <stdio.h>

#define MAX 50

void dfs(int adj[MAX][MAX], int n, int vertex, int visited[MAX]) {
    visited[vertex] = 1;
    printf("%d ", vertex);
    for (int i = 0; i < n; ++i) {
        if (adj[vertex][i] && !visited[i]) {
            dfs(adj, n, i, visited);
        }
    }
}

int is_connected(int adj[MAX][MAX], int n) {
    int visited[MAX] = {0};
    printf("DFS traversal: ");
    dfs(adj, n, 0, visited);
    printf("\n");

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    int adj[MAX][MAX] = {0};
    int n;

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

    if (is_connected(adj, n)) {
        printf("Graph is connected.\n");
    } else {
        printf("Graph is not connected.\n");
    }

    return 0;
}
