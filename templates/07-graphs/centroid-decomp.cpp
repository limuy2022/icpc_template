#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace CD {
// 点分治：统计无根带权树上距离 <= K 的无序点对个数，O(n log^2 n)，1-based
constexpr int CD_N = 100005;
ForwardStar<int, CD_N, CD_N * 2> g;
long long ds[CD_N];
int tot;
int sz[CD_N], mx[CD_N], rt, all, lim;
bool vis[CD_N];
long long ans;
void init(int n) {
    g.init(n);
    fill_n(vis + 1, n, false);
    ans = 0;
}
void find_rt(int u, int p) {
    sz[u] = 1, mx[u] = 0;
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        if (v != p && !vis[v]) {
            find_rt(v, u), sz[u] += sz[v];
            mx[u] = max(mx[u], sz[v]);
        }
    }
    mx[u] = max(mx[u], all - sz[u]);
    if (!rt || mx[u] < mx[rt]) rt = u;
}
void collect(int u, int p, long long d) {
    // 距离超限即剪枝，要求所有边权非负。
    if (d > lim) return;
    ds[tot++] = d;
    for (int i = g.head[u]; i; i = g.line[i].next) {
        auto [v, nxt, w] = g.line[i];
        if (v != p && !vis[v]) collect(v, u, d + w);
    }
}
long long calc(int u, int d0) {
    tot = 0, collect(u, 0, d0);
    sort(ds, ds + tot);
    long long res = 0;
    for (int l = 0, r = tot - 1; l < r; ++l) {
        while (l < r && ds[l] + ds[r] > lim) --r;
        res += r - l;
    }
    return res;
}
void solve(int u) {
    // 先按经过重心统计，再扣掉同一子树内的点对，留给递归处理。
    int size = all;
    vis[u] = true, ans += calc(u, 0);
    for (int i = g.head[u]; i; i = g.line[i].next) {
        auto [v, nxt, w] = g.line[i];
        if (!vis[v]) {
            ans -= calc(v, w);
            all = sz[v] < sz[u] ? sz[v] : size - sz[u], rt = 0, find_rt(v, u);
            solve(rt);
        }
    }
}
long long centroid_decomp_pairs(int n, int K) {
    if (n <= 0) return 0;
    lim = K, all = n, rt = 0, find_rt(1, 0), solve(rt);
    return ans;
}
} // namespace CD
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
