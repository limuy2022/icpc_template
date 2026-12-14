#include <bits/stdc++.h>
using namespace std;
// 1) 无向简单图三元环计数，O(m sqrt m)，1-based
long long count_c3(int n, const vector<pair<int, int>>& edges) {
    vector<int> deg(n + 1), vis(n + 1);
    for (auto [u, v] : edges) ++deg[u], ++deg[v];
    vector<vector<int>> dag(n + 1);
    auto lt = [&](int u, int v) { return deg[u] != deg[v] ? deg[u] < deg[v] : u < v; };
    for (auto [u, v] : edges) (lt(u, v) ? dag[u] : dag[v]).push_back(lt(u, v) ? v : u);
    long long ans = 0;
    for (int u = 1; u <= n; ++u) {
        for (int v : dag[u]) vis[v] = u;
        for (int v : dag[u])
            for (int w : dag[v]) ans += (vis[w] == u);
    }
    return ans;
}
// 2) 无向简单图四元环计数，O(m sqrt m)，1-based
long long count_c4(int n, const vector<pair<int, int>>& edges) {
    vector<int> deg(n + 1), cnt(n + 1);
    vector<vector<int>> g(n + 1), dag(n + 1);
    for (auto [u, v] : edges) g[u].push_back(v), g[v].push_back(u), ++deg[u], ++deg[v];
    auto lt = [&](int u, int v) { return deg[u] != deg[v] ? deg[u] < deg[v] : u < v; };
    for (auto [u, v] : edges) (lt(u, v) ? dag[u] : dag[v]).push_back(lt(u, v) ? v : u);
    long long ans = 0;
    // 固定一个端点，用计数桶配对终点相同的两条二步路径。
    for (int u = 1; u <= n; ++u) {
        for (int v : dag[u])
            for (int w : g[v])
                if (lt(u, w)) ans += cnt[w]++;
        for (int v : dag[u])
            for (int w : g[v])
                if (lt(u, w)) cnt[w] = 0;
    }
    return ans;
}
// 3) 无向正权图最小环（Floyd，O(n^3)，1-based，无环返回 INF）
long long min_cycle_floyd(int n, const vector<vector<long long>>& w) {
    constexpr long long INF = 1LL << 55;
    auto d = w;
    long long ans = INF;
    for (int k = 1; k <= n; ++k) {
        // 先枚举以 k 为最大编号点的环，再允许最短路经过 k。
        for (int i = 1; i < k; ++i)
            for (int j = i + 1; j < k; ++j)
                if (d[i][j] < INF && w[i][k] < INF && w[k][j] < INF)
                    ans = min(ans, d[i][j] + w[i][k] + w[k][j]);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
