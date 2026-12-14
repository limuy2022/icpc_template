#include <bits/stdc++.h>
using namespace std;
// 最小斯坦纳树：求包含关键点集合 keys（k <= 10）的最小连通子图边权和，1-based
long long steiner_tree(int n, const vector<vector<pair<int, long long>>>& g,
                       const vector<int>& keys) {
    int k = (int)keys.size();
    constexpr long long INF = 1LL << 60;
    vector<vector<long long>> dp(1 << k, vector<long long>(n + 1, INF));
    for (int i = 0; i < k; ++i) dp[1 << i][keys[i]] = 0;
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    for (int s = 1; s < (1 << k); ++s) {
        // 先在同一顶点拼接两棵子树，再用多源最短路移动汇合点。
        for (int u = 1; u <= n; ++u) {
            for (int sub = (s - 1) & s; sub > 0; sub = (sub - 1) & s)
                dp[s][u] = min(dp[s][u], dp[sub][u] + dp[s ^ sub][u]);
            if (dp[s][u] < INF) pq.push({dp[s][u], u});
        }
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (du != dp[s][u]) continue;
            for (auto [v, w] : g[u])
                if (du + w < dp[s][v]) dp[s][v] = du + w, pq.push({dp[s][v], v});
        }
    }
    return *min_element(dp[(1 << k) - 1].begin() + 1, dp[(1 << k) - 1].end());
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
