#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 最小树形图（朱刘算法 Chu-Liu/Edmonds），1-based，有向边 {u, v, w}，无解返回 false
struct DEdge {
    int u, v;
    ll w;
};
bool dmst(int n, int root, DEdge edges[], int m, ll& out) {
    constexpr int DMST_N = 2005;
    static ll in[DMST_N];
    static int pre[DMST_N], id[DMST_N], vis[DMST_N];
    const ll INF = LLONG_MAX / 4;
    ll ans = 0;
    while (true) {
        fill_n(in + 1, n, INF);
        fill_n(id + 1, n, -1), fill_n(vis + 1, n, -1);
        for (int j = 0; j < m; j++) {
            auto [u, v, w] = edges[j];
            if (u != v && w < in[v]) in[v] = w, pre[v] = u;
        }
        in[root] = 0;
        for (int i = 1; i <= n; ++i)
            if (in[i] == INF) return false;
        int cnt = 0;
        // 除根外各点先选最小入边，沿前驱找环；环内各点缩成一个点。
        for (int i = 1; i <= n; ++i) {
            ans += in[i];
            int v = i;
            while (vis[v] == -1 && id[v] == -1 && v != root) vis[v] = i, v = pre[v];
            if (v != root && id[v] == -1 && vis[v] == i) {
                ++cnt;
                for (int u = pre[v]; u != v; u = pre[u]) id[u] = cnt;
                id[v] = cnt;
            }
        }
        if (!cnt) break;
        for (int i = 1; i <= n; ++i)
            if (id[i] == -1) id[i] = ++cnt;
        // 跨入缩点的边替代原终点的入边，所以只计两条边的权差。
        for (int j = 0; j < m; j++) {
            auto& e = edges[j];
            int u = id[e.u], v = id[e.v];
            if (u != v) e.w -= in[e.v];
            e.u = u, e.v = v;
        }
        n = cnt, root = id[root];
    }
    out = ans;
    return true;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
