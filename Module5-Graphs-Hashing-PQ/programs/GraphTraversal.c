#include <stdio.h>
#define N 7

int adj[N][N];          /* adjacency matrix, vertices 0..6 = a..g */
int visited[N];
char name[N] = {'a','b','c','d','e','f','g'};

void addEdge(int u, int v) { adj[u][v] = adj[v][u] = 1; }   /* undirected */

void dfs(int v) {                       /* recursive DFS */
    int i;
    visited[v] = 1;
    printf("%c ", name[v]);
    for (i = 0; i < N; i++)
        if (adj[v][i] && !visited[i]) dfs(i);
}

void bfs(int s) {                       /* BFS using a queue */
    int q[N], f = 0, r = 0, i, v;
    for (i = 0; i < N; i++) visited[i] = 0;
    visited[s] = 1; q[r++] = s;
    while (f < r) {
        v = q[f++];
        printf("%c ", name[v]);
        for (i = 0; i < N; i++)
            if (adj[v][i] && !visited[i]) { visited[i] = 1; q[r++] = i; }
    }
}

int main(void) {
    int i;
    /* edges: f-b f-d b-a d-a a-c a-e c-g e-g */
    addEdge(5,1); addEdge(5,3); addEdge(1,0); addEdge(3,0);
    addEdge(0,2); addEdge(0,4); addEdge(2,6); addEdge(4,6);
    printf("DFS from c: "); for (i = 0; i < N; i++) visited[i] = 0; dfs(2); printf("\n");
    printf("DFS from a: "); for (i = 0; i < N; i++) visited[i] = 0; dfs(0); printf("\n");
    printf("BFS from a: "); bfs(0); printf("\n");
    return 0;
}
