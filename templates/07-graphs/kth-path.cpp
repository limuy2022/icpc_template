#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "shortest-path.cpp"
#endif // PDF: endhide
// A* 第 k 短游走，非负边权，s=t 时空路计一次，无解返回 -1。
long long kth_shortest_path(const SP::WG& g, int s, int t, int k) {
    static SP::WG rg;
    static int cnt[GN];
    rg.init(g.n);
    fill_n(cnt + 1, g.n, 0);
    for (int u = 1; u <= g.n; ++u)
        for (int i = g.head[u]; i; i = g.line[i].next)
            rg.add(g.line[i].v, u, g.line[i].val);
    SP::dijkstra(rg, t);
    auto h = SP::dis;
    if (h[s] == SP::INF) return -1;
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> q;
    q.push({h[s], s});
    while (!q.empty()) {
        auto [f, u] = q.top();
        q.pop();
        long long d = f - h[u]; // 堆中按已走距离加反图最短距离排序
        if (++cnt[u] > k) continue;
        if (u == t && cnt[t] == k) return d;
        for (int i = g.head[u]; i; i = g.line[i].next) {
            auto [v, nxt, w] = g.line[i];
            if (h[v] < SP::INF) q.push({d + w + h[v], v});
        }
    }
    return -1;
}
// 正整数 a[0..n-1]，最小值小于 MOD_SP_N，统计 [0,L] 内可表示的数。
constexpr int MOD_SP_N = 200005;
long long mod_shortest_path_count(const int a[], int n, long long L) {
    int m = *min_element(a, a + n);
    static long long d[MOD_SP_N];
    fill_n(d, m, SP::INF);
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> q;
    d[0] = 0, q.push({0, 0});
    while (!q.empty()) {
        auto [du, u] = q.top();
        q.pop();
        if (du != d[u]) continue;
        for (int i = 0; i < n; ++i) {
            int v = (u + 1LL * a[i]) % m;
            if (d[u] + a[i] < d[v]) d[v] = d[u] + a[i], q.push({d[v], v});
        }
    }
    long long ans = 0;
    // 每个可达余数只求最小值，之后可反复加模数。
    for (int r = 0; r < m; ++r)
        if (d[r] != SP::INF && d[r] <= L) ans += (L - d[r]) / m + 1;
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
