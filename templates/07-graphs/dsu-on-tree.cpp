#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "hld.cpp"
#endif // PDF: endhide
int subtree_colors[GN];
void subtree_distinct_colors(const Graph& g, const int col[], int C) {
    HLD::build_hld(g);
    int n = g.n;
    static int count[GN];
    fill_n(count, C, 0);
    int distinct = 0;
    auto add_vertex = [&](int u, int delta) {
        int c = col[u];
        if (count[c] == 0) ++distinct;
        count[c] += delta;
        if (count[c] == 0) --distinct;
    };
    auto add_subtree = [&](int u, int delta) {
        for (int i = HLD::pos[u]; i < HLD::pos[u] + HLD::sub[u]; ++i)
            add_vertex(HLD::rev[i], delta);
    };
    auto dfs = [&](auto&& self, int u, bool keep) -> void {
        // 轻儿子的统计用完就清，保留重儿子的结果，再补回所有轻子树。
        for (int id = g.head[u]; id; id = g.line[id].next) {
            int v = g.line[id].v;
            if (HLD::fa[v] == u && v != HLD::son[u]) self(self, v, false);
        }
        if (HLD::son[u] != -1) self(self, HLD::son[u], true);
        for (int id = g.head[u]; id; id = g.line[id].next) {
            int v = g.line[id].v;
            if (HLD::fa[v] == u && v != HLD::son[u]) add_subtree(v, 1);
        }
        add_vertex(u, 1);
        subtree_colors[u] = distinct;
        if (!keep) add_subtree(u, -1);
    };
    if (n) dfs(dfs, 1, false);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
