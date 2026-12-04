#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
int fa[GN], dep[GN], sub[GN], son[GN], top[GN], pos[GN], rev[GN], hld_tim;
void hld_dfs1(const Graph& g, int u, int p) {
    fa[u] = p, dep[u] = (u == p ? 0 : dep[p] + 1), sub[u] = 1, son[u] = -1;
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        if (v == p) continue;
        hld_dfs1(g, v, u);
        sub[u] += sub[v];
        if (son[u] == -1 || sub[v] > sub[son[u]]) son[u] = v;
    }
}
void hld_dfs2(const Graph& g, int u, int chain) {
    top[u] = chain, pos[u] = ++hld_tim, rev[hld_tim] = u;
    if (son[u] != -1) hld_dfs2(g, son[u], chain);
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        if (v != fa[u] && v != son[u]) hld_dfs2(g, v, v);
    }
}
void build_hld(const Graph& g, int root = 1) {
    if (!g.n) return;
    hld_tim = 0;
    hld_dfs1(g, root, root);
    hld_dfs2(g, root, root);
}
int hld_lca(int u, int v) {
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        u = fa[top[u]];
    }
    return dep[u] < dep[v] ? u : v;
}
template <class Visit>
void hld_path(int u, int v, Visit visit, bool edge_values = false) {
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        visit(pos[top[u]], pos[u] + 1);
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    int l = pos[u] + (int)edge_values, r = pos[v] + 1;
    if (l < r) visit(l, r);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
