#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace HLD {
int fa[GN], dep[GN], sub[GN], son[GN], top[GN], pos[GN], rev[GN], tim;
void dfs1(const Graph& g, int u, int p) {
    fa[u] = p, dep[u] = (u == p ? 0 : dep[p] + 1), sub[u] = 1, son[u] = -1;
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        if (v == p) continue;
        dfs1(g, v, u);
        sub[u] += sub[v];
        if (son[u] == -1 || sub[v] > sub[son[u]]) son[u] = v;
    }
}
void dfs2(const Graph& g, int u, int chain) {
    top[u] = chain, pos[u] = ++tim, rev[tim] = u;
    // 优先走重儿子，保证重链连续，同时整棵子树占连续区间。
    if (son[u] != -1) dfs2(g, son[u], chain);
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        if (v != fa[u] && v != son[u]) dfs2(g, v, v);
    }
}
void build_hld(const Graph& g, int root = 1) {
    if (!g.n) return;
    tim = 0;
    dfs1(g, root, root);
    dfs2(g, root, root);
}
int lca(int u, int v) {
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        u = fa[top[u]];
    }
    return dep[u] < dep[v] ? u : v;
}
template <class Visit> void path(int u, int v, Visit visit, bool edge_values = false) {
    // 每次跳链头更深的一侧；边权放在子节点上，最后跳过 LCA。
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        visit(pos[top[u]], pos[u] + 1);
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    int l = pos[u] + (int)edge_values, r = pos[v] + 1;
    if (l < r) visit(l, r);
}
} // namespace HLD
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
