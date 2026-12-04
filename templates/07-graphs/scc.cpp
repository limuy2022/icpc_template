#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
Graph scc_g;
int scc_count, scc_id[GN], scc_dfn[GN], scc_low[GN], scc_stk[GN];
char scc_in[GN];
int scc_timer, scc_top;
void scc_init(int n) {
    scc_g.init(n);
}
void scc_add(int u, int v) {
    scc_g.add(u, v);
}
void scc_dfs(int u) {
    scc_dfn[u] = scc_low[u] = ++scc_timer;
    scc_stk[scc_top++] = u;
    scc_in[u] = 1;
    for (int i = scc_g.head[u]; i; i = scc_g.line[i].next) {
        int v = scc_g.line[i].v;
        if (!scc_dfn[v]) {
            scc_dfs(v);
            scc_low[u] = min(scc_low[u], scc_low[v]);
        } else if (scc_in[v])
            scc_low[u] = min(scc_low[u], scc_dfn[v]);
    }
    if (scc_low[u] == scc_dfn[u]) {
        ++scc_count;
        while (true) {
            int v = scc_stk[--scc_top];
            scc_in[v] = 0;
            scc_id[v] = scc_count;
            if (v == u) break;
        }
    }
}
void scc_build() { // 编号按逆拓扑序：u->v 跨分量则 scc_id[u] > scc_id[v]
    int n = scc_g.n;
    fill_n(scc_dfn + 1, n, 0);
    fill_n(scc_in + 1, n, 0);
    scc_count = scc_timer = scc_top = 0;
    for (int i = 1; i <= n; ++i)
        if (!scc_dfn[i]) scc_dfs(i);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
