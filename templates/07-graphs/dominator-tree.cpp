#include <bits/stdc++.h>
using namespace std;
namespace DOM {
// 支配树（Lengauer-Tarjan，O((V+E) log V)，1-based，idom[u] 为 u 的直接支配点）
constexpr int DOM_N = 200005;
vector<int> g[DOM_N], rg[DOM_N], buk[DOM_N];
int dfn[DOM_N], rev[DOM_N], fa[DOM_N], semi[DOM_N], idom[DOM_N];
int anc[DOM_N], mn[DOM_N], clk;
void init(int n) {
    clk = 0;
    for (int i = 1; i <= n; ++i) {
        g[i].clear(), rg[i].clear(), buk[i].clear();
        dfn[i] = idom[i] = 0;
    }
}
void dfs(int u) {
    dfn[u] = ++clk, rev[clk] = u;
    semi[u] = anc[u] = mn[u] = u;
    for (int v : g[u]) {
        if (!dfn[v]) fa[v] = u, dfs(v);
        rg[v].push_back(u);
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
        for (int v : rg[u]) {
            if (!dfn[v]) continue;
            find(v);
            if (dfn[semi[mn[v]]] < dfn[semi[u]]) semi[u] = semi[mn[v]];
        }
        buk[semi[u]].push_back(u);
        int p = anc[u] = fa[u];
        for (int v : buk[p]) {
            find(v);
            idom[v] = (semi[mn[v]] == p) ? p : mn[v];
        }
        buk[p].clear();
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
