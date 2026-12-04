#include <bits/stdc++.h>
using namespace std;
// 1) 树的直径（非负边权，返回 {直径长度, {端点 u, v}}，1-based）
pair<long long, pair<int, int>>
tree_diameter(int n, const vector<vector<pair<int, long long>>>& g) {
    auto bfs = [&](int s) {
        vector<long long> d(n + 1, -1);
        queue<int> q;
        d[s] = 0, q.push(s);
        int far = s;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (d[u] > d[far]) far = u;
            for (auto [v, w] : g[u])
                if (d[v] == -1) d[v] = d[u] + w, q.push(v);
        }
        return make_pair(far, d[far]);
    };
    int u = bfs(1).first;
    auto [v, len] = bfs(u);
    return {len, {u, v}};
}
// 2) 欧拉序 RMQ O(1) LCA（1-based，无权树）
constexpr int ELCA_N = 200005, ELCA_LG = 19;
int elca_st[ELCA_LG][ELCA_N * 2], elca_pos[ELCA_N], elca_dep[ELCA_N], elca_tot;
int elca_min(int a, int b) {
    return elca_dep[a] < elca_dep[b] ? a : b;
}
void elca_dfs(int u, int p, const vector<vector<int>>& g) {
    elca_pos[u] = ++elca_tot, elca_st[0][elca_tot] = u;
    for (int v : g[u])
        if (v != p) {
            elca_dep[v] = elca_dep[u] + 1, elca_dfs(v, u, g);
            elca_st[0][++elca_tot] = u;
        }
}
void elca_build(int n, int rt, const vector<vector<int>>& g) {
    elca_tot = 0, elca_dep[rt] = 0, elca_dfs(rt, 0, g);
    for (int k = 1; (1 << k) <= elca_tot; ++k)
        for (int i = 1; i + (1 << k) - 1 <= elca_tot; ++i)
            elca_st[k][i] =
                elca_min(elca_st[k - 1][i], elca_st[k - 1][i + (1 << (k - 1))]);
}
int elca_query(int u, int v) {
    int l = elca_pos[u], r = elca_pos[v];
    if (l > r) swap(l, r);
    int k = 31 - __builtin_clz(r - l + 1);
    return elca_min(elca_st[k][l], elca_st[k][r - (1 << k) + 1]);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
