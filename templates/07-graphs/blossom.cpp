#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 一般图最大匹配（带花树 Edmonds Blossom），1-based，时间 O(V^3)
constexpr int BL_N = 505;
int bl_match[BL_N], bl_fa[BL_N], bl_pre[BL_N], bl_col[BL_N], bl_vis[BL_N], bl_tim;
int bl_find(int x) {
    return bl_fa[x] == x ? x : bl_fa[x] = bl_find(bl_fa[x]);
}
int bl_lca(int u, int v) {
    ++bl_tim;
    while (true) {
        if (u) {
            u = bl_find(u);
            if (bl_vis[u] == bl_tim) return u;
            bl_vis[u] = bl_tim;
            u = bl_pre[bl_match[u]];
        }
        swap(u, v);
    }
}
void bl_shrink(int u, int v, int l, queue<int>& q) {
    while (bl_find(u) != l) {
        bl_pre[u] = v, v = bl_match[u];
        if (bl_col[v] == 2) bl_col[v] = 1, q.push(v);
        bl_fa[bl_find(u)] = l;
        bl_fa[bl_find(v)] = l;
        u = bl_pre[v];
    }
}
bool bl_bfs(const Graph& g, int s) {
    int n = g.n;
    iota(bl_fa + 1, bl_fa + n + 1, 1);
    fill_n(bl_col + 1, n, 0), fill_n(bl_pre + 1, n, 0);
    queue<int> q;
    q.push(s), bl_col[s] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = g.head[u]; i; i = g.line[i].next) {
            int v = g.line[i].v;
            if (bl_find(u) == bl_find(v) || bl_col[v] == 2) continue;
            if (!bl_col[v]) {
                bl_col[v] = 2, bl_pre[v] = u;
                if (!bl_match[v]) {
                    for (int cur = v, nxt; cur; cur = nxt) {
                        nxt = bl_match[bl_pre[cur]];
                        bl_match[cur] = bl_pre[cur], bl_match[bl_pre[cur]] = cur;
                    }
                    return true;
                }
                bl_col[bl_match[v]] = 1, q.push(bl_match[v]);
            } else {
                int l = bl_lca(u, v);
                bl_shrink(u, v, l, q), bl_shrink(v, u, l, q);
            }
        }
    }
    return false;
}
int blossom(const Graph& g) { // g 用 add_undirected 加无向边
    fill_n(bl_match + 1, g.n, 0);
    int ans = 0;
    for (int i = 1; i <= g.n; ++i)
        if (!bl_match[i] && bl_bfs(g, i)) ++ans;
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
