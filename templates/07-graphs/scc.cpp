#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace SCC {
Graph g;
int cnt, id[GN], dfn[GN], low[GN], stk[GN];
char in[GN];
int timer, top;
void init(int n) {
    g.init(n);
}
void add(int u, int v) {
    g.add(u, v);
}
void dfs(int u) {
    dfn[u] = low[u] = ++timer;
    stk[top++] = u;
    in[u] = 1;
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        // 树边回溯用 low[v]；已访问点只看仍在栈中的，用 dfn[v]。
        if (!dfn[v]) {
            dfs(v);
            low[u] = min(low[u], low[v]);
        } else if (in[v])
            low[u] = min(low[u], dfn[v]);
    }
    // u 是当前分量的根，从栈顶弹到 u 为止，同批点共用编号。
    if (low[u] == dfn[u]) {
        ++cnt;
        while (true) {
            int v = stk[--top];
            in[v] = 0;
            id[v] = cnt;
            if (v == u) break;
        }
    }
}
void build() { // 编号按逆拓扑序：u->v 跨分量则 id[u] > id[v]
    int n = g.n;
    fill_n(dfn + 1, n, 0);
    fill_n(in + 1, n, 0);
    cnt = timer = top = 0;
    for (int i = 1; i <= n; ++i)
        if (!dfn[i]) dfs(i);
}
} // namespace SCC
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
