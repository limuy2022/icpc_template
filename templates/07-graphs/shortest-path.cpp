#include <bits/stdc++.h>
using namespace std;
// 最短路：Dijkstra、SPFA（判负环）、Johnson 全源最短路（1-based）
constexpr long long SP_INF = 1LL << 60;
vector<long long> dijkstra(int n, int s,
                           const vector<vector<pair<int, long long>>>& g) {
    vector<long long> d(n + 1, SP_INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    d[s] = 0, pq.push({0, s});
    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        // 堆中可能保留同一点的旧距离，过期条目不能再次扩展。
        if (du != d[u]) continue;
        for (auto [v, w] : g[u])
            if (du + w < d[v]) d[v] = du + w, pq.push({d[v], v});
    }
    return d;
}
// SPFA（可多源）：存在负环返回 false，否则 d[1..n] 为最短路
bool spfa(int n, const vector<int>& srcs, const vector<vector<pair<int, long long>>>& g,
          vector<long long>& d) {
    d.assign(n + 1, SP_INF);
    vector<int> cnt(n + 1), inq(n + 1);
    queue<int> q;
    for (int s : srcs) d[s] = 0, q.push(s), inq[s] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop(), inq[u] = 0;
        for (auto [v, w] : g[u]) {
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                if (++cnt[v] > n) return false;
                if (!inq[v]) inq[v] = 1, q.push(v);
            }
        }
    }
    return true;
}
// Johnson 全源最短路（支持负权边）：有负环返回空矩阵
vector<vector<long long>> johnson(int n,
                                  const vector<vector<pair<int, long long>>>& g) {
    vector<int> all(n);
    iota(all.begin(), all.end(), 1);
    vector<long long> h;
    if (!spfa(n, all, g, h)) return {};
    vector<vector<pair<int, long long>>> ng(n + 1);
    // 势函数满足最短路三角不等式，重标后边权非负，最后还原距离。
    for (int u = 1; u <= n; ++u)
        for (auto [v, w] : g[u]) ng[u].push_back({v, w + h[u] - h[v]});
    vector<vector<long long>> dist(n + 1);
    for (int s = 1; s <= n; ++s) {
        dist[s] = dijkstra(n, s, ng);
        for (int t = 1; t <= n; ++t)
            if (dist[s][t] < SP_INF) dist[s][t] += h[t] - h[s];
    }
    return dist;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
