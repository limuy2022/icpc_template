#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 最小斯坦纳树：求包含关键点集合 keys（k <= 10）的最小连通子图边权和，1-based
constexpr int STEIN_K = 10;
long long steiner_tree(const ForwardStar<long long>& g, const int keys[], int k) {
    int n = g.n;
    if (!k) return 0;
    constexpr long long INF = 1LL << 60;
    static long long dp[1 << STEIN_K][GN];
    for (int s = 1; s < (1 << k); ++s) fill_n(dp[s] + 1, n, INF);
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
            for (int i = g.head[u]; i; i = g.line[i].next) {
                auto [v, nxt, w] = g.line[i];
                if (du + w < dp[s][v]) dp[s][v] = du + w, pq.push({dp[s][v], v});
            }
        }
    }
    auto d = dp[(1 << k) - 1];
    long long res = *min_element(d + 1, d + n + 1);
    return res >= INF ? -1 : res; // 关键点不连通返回 -1
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
