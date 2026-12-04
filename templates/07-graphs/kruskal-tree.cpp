#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// Kruskal 重构树：n 个原点 + 最多 n-1 个边点（编号 n+1..2n-1），点权 krt_val[u] 为合并边权
// 两点路径最大边权最小值 = 重构树上 LCA(u, v) 的点权
constexpr int KRT_N = 200005;
int krt_fa[KRT_N * 2], krt_ls[KRT_N * 2], krt_rs[KRT_N * 2], krt_dsu[KRT_N * 2],
    krt_tot;
ll krt_val[KRT_N * 2];
int krt_find(int x) {
    return krt_dsu[x] == x ? x : krt_dsu[x] = krt_find(krt_dsu[x]);
}
struct KEdge {
    int u, v;
    ll w;
};
int build_kruskal_tree(int n, vector<KEdge> edges) { // 返回总点数 krt_tot
    sort(edges.begin(), edges.end(), [](KEdge a, KEdge b) { return a.w < b.w; });
    krt_tot = n;
    iota(krt_dsu + 1, krt_dsu + 2 * n + 1, 1);
    fill_n(krt_fa + 1, 2 * n, 0), fill_n(krt_ls + 1, 2 * n, 0),
        fill_n(krt_rs + 1, 2 * n, 0);
    for (auto [u, v, w] : edges) {
        u = krt_find(u), v = krt_find(v);
        if (u == v) continue;
        int cur = ++krt_tot;
        krt_val[cur] = w, krt_ls[cur] = u, krt_rs[cur] = v;
        krt_fa[u] = krt_fa[v] = krt_dsu[u] = krt_dsu[v] = cur;
    }
    return krt_tot;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
