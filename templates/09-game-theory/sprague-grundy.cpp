#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
int sg[GN];
void sg_dag(const Graph& g) {
    int n = g.n;
    static int in[GN], q[GN], seen[GN + 1];
    fill_n(in + 1, n, 0);
    for (int u = 1; u <= n; ++u)
        for (int i = g.head[u]; i; i = g.line[i].next) ++in[g.line[i].v];
    int l = 0, r = 0;
    for (int u = 1; u <= n; ++u)
        if (!in[u]) q[r++] = u;
    while (l < r) {
        int u = q[l++];
        for (int i = g.head[u]; i; i = g.line[i].next)
            if (--in[g.line[i].v] == 0) q[r++] = g.line[i].v;
    }
    fill_n(seen, n + 1, 0);
    // 逆拓扑序保证后继已求出，当前点取后继 SG 集合的 mex。
    for (int i = r - 1; i >= 0; --i) {
        int u = q[i], stamp = i + 1;
        sg[u] = 0;
        for (int e = g.head[u]; e; e = g.line[e].next) seen[sg[g.line[e].v]] = stamp;
        while (seen[sg[u]] == stamp) ++sg[u];
    }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
