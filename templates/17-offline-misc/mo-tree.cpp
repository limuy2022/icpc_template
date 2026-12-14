#include <bits/stdc++.h>
using namespace std;
// 树上莫队（欧拉括号序：路径 u-v 不同点权颜色数，1-based）
vector<int> mo_tree_distinct(int n, const vector<vector<int>>& adj,
                             const vector<int>& col, const vector<pair<int, int>>& qs,
                             int max_val) {
    int lg = 1;
    while ((1 << lg) <= n) ++lg;
    vector<vector<int>> up(lg, vector<int>(n + 1));
    vector<int> dep(n + 1), st(n + 1), ed(n + 1), eu(1);
    function<void(int, int)> dfs = [&](int u, int p) {
        up[0][u] = p;
        for (int k = 1; k < lg; ++k) up[k][u] = up[k - 1][up[k - 1][u]];
        st[u] = (int)eu.size(), eu.push_back(u);
        for (int v : adj[u])
            if (v != p) dep[v] = dep[u] + 1, dfs(v, u);
        ed[u] = (int)eu.size(), eu.push_back(u);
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
    vector<TQ> tqs;
    for (int i = 0; i < (int)qs.size(); ++i) {
        auto [u, v] = qs[i];
        if (st[u] > st[v]) swap(u, v);
        int w = lca(u, v);
        // 欧拉序中出现两次的点抵消；两端不为祖孙时需额外计入 LCA。
        if (w == u)
            tqs.push_back({st[u], st[v], 0, i});
        else
            tqs.push_back({ed[u], st[v], w, i});
    }
    int B = max(1, (int)sqrt(2 * n));
    sort(tqs.begin(), tqs.end(), [&](const TQ& x, const TQ& y) {
        if (x.l / B != y.l / B) return x.l / B < y.l / B;
        return (x.l / B & 1) ? x.r > y.r : x.r < y.r;
    });
    vector<int> cnt(max_val + 1), vis(n + 1), ans(qs.size());
    int cur = 0, L = 1, R = 0;
    auto tog = [&](int u) {
        if (vis[u] ^= 1)
            cur += (++cnt[col[u]] == 1);
        else
            cur -= (--cnt[col[u]] == 0);
    };
    for (auto [l, r, lc, id] : tqs) {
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
