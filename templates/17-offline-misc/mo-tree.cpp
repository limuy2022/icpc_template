#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
constexpr int MOT_N = 200005;
using MoTree = ForwardStar<int, MOT_N, MOT_N * 2>;
// 树上莫队（欧拉括号序：路径 u-v 不同点权颜色数，1-based）
vector<int> mo_tree_distinct(const MoTree& adj, const vector<int>& col,
                             const vector<pair<int, int>>& qs, int max_val) {
    int n = adj.n, lg = 1;
    while ((1 << lg) <= n) ++lg;
    static int up[__lg(MOT_N) + 1][MOT_N];
    static int dep[MOT_N], st[MOT_N], ed[MOT_N], eu[2 * MOT_N];
    int tot = 0;
    function<void(int, int)> dfs = [&](int u, int p) {
        up[0][u] = p;
        for (int k = 1; k < lg; ++k) up[k][u] = up[k - 1][up[k - 1][u]];
        st[u] = ++tot, eu[tot] = u;
        for (int i = adj.head[u]; i; i = adj.line[i].next) {
            int v = adj.line[i].v;
            if (v != p) dep[v] = dep[u] + 1, dfs(v, u);
        }
        ed[u] = ++tot, eu[tot] = u;
    };
    dfs(1, 0);
    auto lca = [&](int u, int v) {
        if (dep[u] < dep[v]) swap(u, v);
        for (int k = lg - 1; k >= 0; --k)
            if (dep[u] - (1 << k) >= dep[v]) u = up[k][u];
        if (u == v) return u;
        for (int k = lg - 1; k >= 0; --k)
            if (up[k][u] != up[k][v]) u = up[k][u], v = up[k][v];
        return up[0][u];
    };
    struct TQ {
        int l, r, lc, id;
    };
    static TQ tqs[MOT_N];
    int m = qs.size();
    for (int i = 0; i < (int)qs.size(); ++i) {
        auto [u, v] = qs[i];
        if (st[u] > st[v]) swap(u, v);
        int w = lca(u, v);
        // 欧拉序中出现两次的点抵消；两端不为祖孙时需额外计入 LCA。
        if (w == u)
            tqs[i] = {st[u], st[v], 0, i};
        else
            tqs[i] = {ed[u], st[v], w, i};
    }
    int B = max(1, (int)sqrt(2 * n));
    sort(tqs, tqs + m, [&](const TQ& x, const TQ& y) {
        if (x.l / B != y.l / B) return x.l / B < y.l / B;
        return (x.l / B & 1) ? x.r > y.r : x.r < y.r;
    });
    static int cnt[MOT_N], vis[MOT_N];
    fill_n(cnt, max_val + 1, 0), fill_n(vis + 1, n, 0);
    vector<int> ans(m);
    int cur = 0, L = 1, R = 0;
    auto tog = [&](int u) {
        if (vis[u] ^= 1)
            cur += (++cnt[col[u]] == 1);
        else
            cur -= (--cnt[col[u]] == 0);
    };
    for (int i = 0; i < m; i++) {
        auto [l, r, lc, id] = tqs[i];
        while (L > l) tog(eu[--L]);
        while (R < r) tog(eu[++R]);
        while (L < l) tog(eu[L++]);
        while (R > r) tog(eu[R--]);
        if (lc) tog(lc);
        ans[id] = cur;
        if (lc) tog(lc);
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
