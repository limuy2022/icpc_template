#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace SP {
using WG = ForwardStar<long long>;
constexpr long long INF = 1LL << 60;
constexpr __int128_t INF128 = (__int128_t)1 << 120;
long long dis[GN];
__int128_t h[GN], d128[GN];
int cnt[GN];
bool inq[GN];
void dijkstra(const WG& g, int s, bool reweight = false) {
    fill_n(d128 + 1, g.n, INF128);
    using P = pair<__int128_t, int>;
    priority_queue<P, vector<P>, greater<P>> q;
    d128[s] = 0, q.push({0, s});
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (d != d128[u]) continue; // 跳过堆中过期旧距离
        for (int i = g.head[u]; i; i = g.line[i].next) {
            auto [v, nxt, w] = g.line[i];
            __int128_t ew = reweight ? (__int128_t)w + h[u] - h[v] : w;
            if (d128[u] + ew < d128[v]) d128[v] = d128[u] + ew, q.push({d128[v], v});
        }
    }
    for (int v = 1; v <= g.n; ++v)
        dis[v] = d128[v] >= INF128
                     ? INF
                     : (long long)(reweight ? d128[v] + h[v] - h[s] : d128[v]);
}
// 多源传 src[1..k]。省略源点相当于超级源向每个点连零边。
bool spfa(const WG& g, const int src[] = nullptr, int k = 0) {
    fill_n(d128 + 1, g.n, INF128);
    fill_n(cnt + 1, g.n, 0);
    fill_n(inq + 1, g.n, false);
    queue<int> q;
    for (int i = 1; i <= (src ? k : g.n); ++i) {
        int u = src ? src[i] : i;
        if (!inq[u]) d128[u] = 0, q.push(u), inq[u] = true;
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop(), inq[u] = false;
        for (int i = g.head[u]; i; i = g.line[i].next) {
            auto [v, nxt, w] = g.line[i];
            if (d128[u] + w >= d128[v]) continue;
            d128[v] = d128[u] + w;
            cnt[v] = cnt[u] + 1; // 记路径边数，重边可连续松弛同一点
            if (cnt[v] >= g.n) return false;
            if (!inq[v]) q.push(v), inq[v] = true;
        }
    }
    for (int v = 1; v <= g.n; ++v)
        dis[v] = d128[v] >= INF128 ? INF : (long long)d128[v];
    return true;
}
template <class Visit> bool johnson(const WG& g, Visit visit) {
    if (!spfa(g)) return false;
    copy_n(d128 + 1, g.n, h + 1);
    // 路径上的势差相消，逐行还原并处理，无需常驻平方空间。
    for (int s = 1; s <= g.n; ++s) dijkstra(g, s, true), visit(s, dis);
    return true;
}
} // namespace SP
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
