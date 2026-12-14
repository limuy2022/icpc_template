#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "hld.cpp"
#endif // PDF: endhide
namespace TD {
long long d[GN], sum[GN];
int n;
void init(const Graph& g, int root = 1) {
    n = g.n;
    HLD::build_hld(g, root);
    fill_n(d + 1, n, 0);
}
void add(int u, int v, long long w, bool edge = false) {
    int p = HLD::lca(u, v), f = HLD::fa[p];
    d[u] += w, d[v] += w;
    // 两端向上汇合。边差分不保留 LCA，点差分保留一次，根的父亲为自己。
    d[p] -= w;
    if (edge)
        d[p] -= w;
    else if (f != p)
        d[f] -= w;
}
void finish() {
    for (int i = n; i > 1; --i) {
        int u = HLD::rev[i];
        d[HLD::fa[u]] += d[u];
    }
}
// 独立计算每个点到其余点的距离和，单位边权。
void reroot() {
    int r = HLD::rev[1];
    sum[r] = 0;
    for (int u = 1; u <= n; ++u) sum[r] += HLD::dep[u];
    for (int i = 2; i <= n; ++i) {
        int u = HLD::rev[i];
        // 根移入 u 的子树，里面的点近一步，外面的点远一步。
        sum[u] = sum[HLD::fa[u]] + n - 2 * HLD::sub[u];
    }
}
} // namespace TD
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
