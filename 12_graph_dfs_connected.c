#include <stdio.h>

#define MAX 20

int a[MAX][MAX];
int vis[MAX];
int n;

void dfs(int v) {
    vis[v] = 1;
    printf("%d ", v);
    for (int j = 0; j < n; j++) {
        if (a[v][j] == 1 && vis[j] == 0) {
            dfs(j);
        }
    }
}

int main() {
    int count = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter %d x %d adjacency matrix:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);
        }
        vis[i] = 0;
    }

    printf("DFS traversal: ");
    dfs(0);
    printf("\n");

    for (int i = 0; i < n; i++) {
        if (vis[i] == 1) {
            count++;
        }
    }

    if (count == n) {
        printf("Graph is connected.\n");
    } else {
        printf("Graph is not connected.\n");
    }

    return 0;
}
