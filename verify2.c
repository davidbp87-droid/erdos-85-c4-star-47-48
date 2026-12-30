/* Independent second implementation: reads edge lists from stdin
   (format: n m, then m lines "i j"), checks min degree >= 7 and
   C4-freeness by counting, for each vertex v, the pairs of its
   neighbours: a repeated pair over two distinct centres is a C4. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 2;
    static unsigned char adj[128][128];
    static int deg[128];
    for (int e = 0; e < m; e++) {
        int i, j;
        if (scanf("%d %d", &i, &j) != 2) return 2;
        if (i < 0 || j < 0 || i >= n || j >= n || i == j) return 3;
        if (adj[i][j]) return 4;
        adj[i][j] = adj[j][i] = 1;
        deg[i]++; deg[j]++;
    }
    int mind = 1 << 30, maxd = 0;
    for (int i = 0; i < n; i++) {
        if (deg[i] < mind) mind = deg[i];
        if (deg[i] > maxd) maxd = deg[i];
    }
    if (mind < 7) { printf("FAIL min degree %d\n", mind); return 1; }
    static int centre[128][128];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) centre[i][j] = -1;
    for (int v = 0; v < n; v++)
        for (int a = 0; a < n; a++) if (adj[v][a])
            for (int b = a + 1; b < n; b++) if (adj[v][b]) {
                if (centre[a][b] != -1) {
                    printf("FAIL C4: pair %d,%d centres %d,%d\n",
                           a, b, centre[a][b], v);
                    return 1;
                }
                centre[a][b] = v;
            }
    printf("PASS n=%d edges=%d degrees %d..%d C4-free\n", n, m, mind, maxd);
    return 0;
}
