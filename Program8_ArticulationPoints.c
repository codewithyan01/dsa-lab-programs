#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int n;
int disc[MAX], low[MAX], visited[MAX], parent[MAX], ap[MAX];
int timer;

int min(int a, int b) {
    return (a < b) ? a : b;
}

void dfs(int u) {
    int children = 0, v;
    visited[u] = 1;
    disc[u] = low[u] = ++timer;
    for (v = 0; v < n; v++) {
        if (adj[u][v] == 0) continue;
        if (!visited[v]) {
            children++;
            parent[v] = u;
            dfs(v);
            low[u] = min(low[u], low[v]);
            /* u is articulation point if:
               1) u is root and has more than one child, or
               2) u is not root and low[v] >= disc[u] */
            if (parent[u] == -1 && children > 1) ap[u] = 1;
            if (parent[u] != -1 && low[v] >= disc[u]) ap[u] = 1;
        } else if (v != parent[u]) {
            low[u] = min(low[u], disc[v]);
        }
    }
}

int main() {
    int i, j, found = 0;
    printf("Enter number of routers: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix (%d x %d):\n", n, n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &adj[i][j]);

    for (i = 0; i < n; i++) {
        visited[i] = 0;
        parent[i] = -1;
        ap[i] = 0;
    }
    timer = 0;
    for (i = 0; i < n; i++)
        if (!visited[i]) dfs(i);

    printf("Routers whose removal disconnects the network:\n");
    for (i = 0; i < n; i++) {
        if (ap[i]) {
            printf("Router %d\n", i);
            found = 1;
        }
    }
    if (!found) printf("None\n");
    return 0;
}
