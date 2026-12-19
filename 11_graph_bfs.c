#include <stdio.h>

#define MAX 20

int a[MAX][MAX];
int vis[MAX];
int q[MAX];
int n;

void bfs(int src) {
    int front = 0, rear = 0;
    vis[src] = 1;
    q[rear++] = src;

    printf("BFS traversal: ");
    while (front < rear) {
        int u = q[front++];
        printf("%d ", u);
        for (int j = 0; j < n; j++) {
            if (a[u][j] == 1 && vis[j] == 0) {
                vis[j] = 1;
                q[rear++] = j;
            }
        }
    }
    printf("\n");
}

int main() {
    int src;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter %d x %d adjacency matrix:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &a[i][j]);
        }
        vis[i] = 0;
    }

    printf("Enter source vertex (0-%d): ", n - 1);
    scanf("%d", &src);

    bfs(src);
    return 0;
}
