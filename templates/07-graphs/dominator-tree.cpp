#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace DOM {
// 支配树（Lengauer-Tarjan，O((V+E) log V)，1-based，idom[u] 为 u 的直接支配点）
constexpr int DOM_N = 200005;
constexpr int DOM_M = 400005;
ForwardStar<int, DOM_N, DOM_M> g, rg;
int buk[DOM_N], link_to[DOM_N];
int dfn[DOM_N], rev[DOM_N], fa[DOM_N], semi[DOM_N], idom[DOM_N];
int anc[DOM_N], mn[DOM_N], clk;
void init(int n) {
    clk = 0;
    g.init(n), rg.init(n);
    for (int i = 1; i <= n; ++i) {
        buk[i] = 0;
        dfn[i] = idom[i] = 0;
    }
}
void dfs(int u) {
    dfn[u] = ++clk, rev[clk] = u;
    semi[u] = anc[u] = mn[u] = u;
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        if (!dfn[v]) fa[v] = u, dfs(v);
        rg.add(v, u);
    }
}
int find(int u) {
    if (anc[u] == u) return u;
    int r = find(anc[u]);
    // 路径压缩时一并维护半支配点 DFS 序最小的代表。
    if (dfn[semi[mn[anc[u]]]] < dfn[semi[mn[u]]]) mn[u] = mn[anc[u]];
    return anc[u] = r;
}
void build(int rt) {
    dfs(rt);
    // 逆 DFS 序求半支配点，不可达的前驱不参与计算。
    for (int i = clk; i >= 2; --i) {
        int u = rev[i];
        for (int j = rg.head[u]; j; j = rg.line[j].next) {
            int v = rg.line[j].v;
            if (!dfn[v]) continue;
            find(v);
            if (dfn[semi[mn[v]]] < dfn[semi[u]]) semi[u] = semi[mn[v]];
        }
        // 每个点只入桶一次，直接借点号串成链。
        link_to[u] = buk[semi[u]], buk[semi[u]] = u;
        int p = anc[u] = fa[u];
        for (int v = buk[p]; v; v = link_to[v]) {
            find(v);
            idom[v] = (semi[mn[v]] == p) ? p : mn[v];
        }
        buk[p] = 0;
    }
    // 按正序修正暂存的支配关系，此时祖先的直接支配点已确定。
    for (int i = 2; i <= clk; ++i) {
        int u = rev[i];
        if (idom[u] != semi[u]) idom[u] = idom[idom[u]];
    }
    idom[rt] = rt;
}
} // namespace DOM
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
