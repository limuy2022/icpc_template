#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "shortest-path.cpp"
#endif // PDF: endhide
// 1) A* k 短路（允许重边与非负边权，1-based，无解返回 -1）
long long kth_shortest_path(int n, int s, int t, int k,
                            const vector<vector<pair<int, long long>>>& g) {
    vector<vector<pair<int, long long>>> rg(n + 1);
    for (int u = 1; u <= n; ++u)
        for (auto [v, w] : g[u]) rg[v].push_back({u, w});
    auto h = dijkstra(n, t, rg);
    if (h[s] >= SP_INF) return -1;
    using P = pair<long long, int>; // {f = g + h, u}
    priority_queue<P, vector<P>, greater<P>> pq;
    vector<int> cnt(n + 1);
    pq.push({h[s], s});
    // 以已走距离加反图最短距离排序，同一顶点允许多次出队。
    while (!pq.empty()) {
        auto [f, u] = pq.top();
        pq.pop();
        long long d = f - h[u];
        if (++cnt[u] > k) continue;
        if (u == t && cnt[t] == k) return d;
        for (auto [v, w] : g[u])
            if (h[v] < SP_INF) pq.push({d + w + h[v], v});
    }
    return -1;
}
// 2) 同余最短路：给定正整数集合 a，求 [0, L] 中能被非负整数线性组合表出的个数
long long mod_shortest_path_count(const vector<int>& a, long long L) {
    int m = *min_element(a.begin(), a.end());
    vector<long long> d(m, SP_INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    d[0] = 0, pq.push({0, 0});
    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != d[u]) continue;
        for (int x : a) {
            int v = (u + x) % m;
            if (du + x < d[v]) d[v] = du + x, pq.push({d[v], v});
        }
    }
    long long ans = 0;
    // 每个余数只求最小可达值，之后可反复加模数。
    for (int r = 0; r < m; ++r)
        if (d[r] <= L) ans += (L - d[r]) / m + 1;
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
