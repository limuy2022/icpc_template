#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace BL {
// 一般图最大匹配（带花树 Edmonds Blossom），1-based，时间 O(V^3)
constexpr int BL_N = 505;
int match[BL_N], fa[BL_N], pre[BL_N], col[BL_N], vis[BL_N], tim;
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
int lca(int u, int v) {
    ++tim;
    // 两端沿匹配边和前驱边交替上跳，首次重访处就是花托。
    while (true) {
        if (u) {
            u = find(u);
            if (vis[u] == tim) return u;
            vis[u] = tim;
            u = pre[match[u]];
        }
        swap(u, v);
    }
}
void shrink(int u, int v, int l, queue<int>& q) {
    // 缩花时重设交替路前驱，原内点也可能向花外扩展。
    while (find(u) != l) {
        pre[u] = v, v = match[u];
        if (col[v] == 2) col[v] = 1, q.push(v);
        if (find(u) == u) fa[u] = l;
        if (find(v) == v) fa[v] = l;
        u = pre[v];
    }
}
bool bfs(const Graph& g, int s) {
    int n = g.n;
    iota(fa + 1, fa + n + 1, 1);
    fill_n(col + 1, n, 0), fill_n(pre + 1, n, 0);
    queue<int> q;
    q.push(s), col[s] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = g.head[u]; i; i = g.line[i].next) {
            int v = g.line[i].v;
            if (find(u) == find(v) || col[v] == 2) continue;
            if (!col[v]) {
                col[v] = 2, pre[v] = u;
                if (!match[v]) {
                    // 沿前驱回溯，依次交换增广路上的匹配边与非匹配边。
                    for (int cur = v, nxt; cur; cur = nxt) {
                        nxt = match[pre[cur]];
                        match[cur] = pre[cur], match[pre[cur]] = cur;
                    }
                    return true;
                }
                col[match[v]] = 1, q.push(match[v]);
            } else {
                int l = lca(u, v);
                shrink(u, v, l, q), shrink(v, u, l, q);
            }
        }
    }
    return false;
}
int blossom(const Graph& g) { // g 用 add_undirected 加无向边
    fill_n(match + 1, g.n, 0);
    int ans = 0;
    for (int i = 1; i <= g.n; ++i)
        if (!match[i] && bfs(g, i)) ++ans;
    return ans;
}
} // namespace BL
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
