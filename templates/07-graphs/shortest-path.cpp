#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace SP {
using WG = ForwardStar<long long>;
constexpr long long INF = 1LL << 60;
long long dis[GN], h[GN];
int cnt[GN];
bool inq[GN];
void dijkstra(const WG& g, int s, bool reweight = false) {
    fill_n(dis + 1, g.n, INF);
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> q;
    dis[s] = 0, q.push({0, s});
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (d != dis[u]) continue; // 跳过堆中过期旧距离
        for (int i = g.head[u]; i; i = g.line[i].next) {
            auto [v, nxt, w] = g.line[i];
            if (reweight) w += h[u] - h[v];
            if (dis[u] + w < dis[v]) dis[v] = dis[u] + w, q.push({dis[v], v});
        }
    }
}
// 多源传 src[1..k]。省略源点相当于超级源向每个点连零边。
bool spfa(const WG& g, const int src[] = nullptr, int k = 0) {
    fill_n(dis + 1, g.n, INF);
    fill_n(cnt + 1, g.n, 0);
    fill_n(inq + 1, g.n, false);
    queue<int> q;
    for (int i = 1; i <= (src ? k : g.n); ++i) {
        int u = src ? src[i] : i;
        if (!inq[u]) dis[u] = 0, q.push(u), inq[u] = true;
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop(), inq[u] = false;
        for (int i = g.head[u]; i; i = g.line[i].next) {
            auto [v, nxt, w] = g.line[i];
            if (dis[u] + w >= dis[v]) continue;
            dis[v] = dis[u] + w;
            cnt[v] = cnt[u] + 1; // 记路径边数，重边可连续松弛同一点
            if (cnt[v] >= g.n) return false;
            if (!inq[v]) q.push(v), inq[v] = true;
        }
    }
    return true;
}
template <class Visit> bool johnson(const WG& g, Visit visit) {
    if (!spfa(g)) return false;
    copy_n(dis + 1, g.n, h + 1);
    for (int s = 1; s <= g.n; ++s) {
        dijkstra(g, s, true);
        // 路径上的势差相消，逐行还原并处理，无需常驻平方空间。
        for (int v = 1; v <= g.n; ++v)
            if (dis[v] < INF) dis[v] += h[v] - h[s];
        visit(s, dis);
    }
    return true;
}
} // namespace SP
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
