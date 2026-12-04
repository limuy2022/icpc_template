#include <bits/stdc++.h>
using namespace std;
// 支配树（Lengauer-Tarjan，O((V+E) log V)，1-based，dom_idom[u] 为 u 的直接支配点）
constexpr int DOM_N = 200005;
vector<int> dom_g[DOM_N], dom_rg[DOM_N], dom_buk[DOM_N];
int dom_dfn[DOM_N], dom_rev[DOM_N], dom_fa[DOM_N], dom_semi[DOM_N], dom_idom[DOM_N];
int dom_anc[DOM_N], dom_mn[DOM_N], dom_clk;
void dom_init(int n) {
    dom_clk = 0;
    for (int i = 1; i <= n; ++i) {
        dom_g[i].clear(), dom_rg[i].clear(), dom_buk[i].clear();
        dom_dfn[i] = dom_idom[i] = 0;
    }
}
void dom_dfs(int u) {
    dom_dfn[u] = ++dom_clk, dom_rev[dom_clk] = u;
    dom_semi[u] = dom_anc[u] = dom_mn[u] = u;
    for (int v : dom_g[u]) {
        if (!dom_dfn[v]) dom_fa[v] = u, dom_dfs(v);
        dom_rg[v].push_back(u);
    }
}
int dom_find(int u) {
    if (dom_anc[u] == u) return u;
    int r = dom_find(dom_anc[u]);
    if (dom_dfn[dom_semi[dom_mn[dom_anc[u]]]] < dom_dfn[dom_semi[dom_mn[u]]])
        dom_mn[u] = dom_mn[dom_anc[u]];
    return dom_anc[u] = r;
}
void dom_build(int rt) {
    dom_dfs(rt);
    for (int i = dom_clk; i >= 2; --i) {
        int u = dom_rev[i];
        for (int v : dom_rg[u]) {
            if (!dom_dfn[v]) continue;
            dom_find(v);
            if (dom_dfn[dom_semi[dom_mn[v]]] < dom_dfn[dom_semi[u]])
                dom_semi[u] = dom_semi[dom_mn[v]];
        }
        dom_buk[dom_semi[u]].push_back(u);
        int p = dom_anc[u] = dom_fa[u];
        for (int v : dom_buk[p]) {
            dom_find(v);
            dom_idom[v] = (dom_semi[dom_mn[v]] == p) ? p : dom_mn[v];
        }
        dom_buk[p].clear();
    }
    for (int i = 2; i <= dom_clk; ++i) {
        int u = dom_rev[i];
        if (dom_idom[u] != dom_semi[u]) dom_idom[u] = dom_idom[dom_idom[u]];
    }
    dom_idom[rt] = rt;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
