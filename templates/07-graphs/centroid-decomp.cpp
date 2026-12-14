#include <bits/stdc++.h>
using namespace std;
namespace CD {
// 点分治：统计无根带权树上距离 <= K 的无序点对个数，O(n log^2 n)，1-based
constexpr int CD_N = 100005;
vector<pair<int, int>> g[CD_N];
int sz[CD_N], mx[CD_N], rt, all, lim;
bool vis[CD_N];
long long ans;
void init(int n) {
    for (int i = 1; i <= n; ++i) g[i].clear(), vis[i] = false;
    ans = 0;
}
void find_rt(int u, int p) {
    sz[u] = 1, mx[u] = 0;
    for (auto [v, w] : g[u])
        if (v != p && !vis[v]) {
            find_rt(v, u), sz[u] += sz[v];
            mx[u] = max(mx[u], sz[v]);
        }
    mx[u] = max(mx[u], all - sz[u]);
    if (!rt || mx[u] < mx[rt]) rt = u;
}
void collect(int u, int p, int d, vector<int>& ds) {
    // 距离超限即剪枝，要求所有边权非负。
    if (d > lim) return;
    ds.push_back(d);
    for (auto [v, w] : g[u])
        if (v != p && !vis[v]) collect(v, u, d + w, ds);
}
long long calc(int u, int d0) {
    static vector<int> ds;
    ds.clear(), collect(u, 0, d0, ds);
    sort(ds.begin(), ds.end());
    long long res = 0;
    for (int l = 0, r = (int)ds.size() - 1; l < r; ++l) {
        while (l < r && ds[l] + ds[r] > lim) --r;
        res += r - l;
    }
    return res;
}
void solve(int u) {
    // 先按经过重心统计，再扣掉同一子树内的点对，留给递归处理。
    vis[u] = true, ans += calc(u, 0);
    for (auto [v, w] : g[u])
        if (!vis[v]) {
            ans -= calc(v, w);
            all = sz[v], rt = 0, find_rt(v, u);
            solve(rt);
        }
}
long long centroid_decomp_pairs(int n, int K) {
    lim = K, all = n, rt = 0, find_rt(1, 0), solve(rt);
    return ans;
}
} // namespace CD
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
