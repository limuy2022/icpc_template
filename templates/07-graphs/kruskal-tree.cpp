#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
namespace KRT {
// Kruskal 重构树：n 个原点 + 最多 n-1 个边点（编号 n+1..2n-1），点权 val[u] 为合并边权
// 两点路径最大边权最小值 = 重构树上 LCA(u, v) 的点权
constexpr int KRT_N = 200005;
int fa[KRT_N * 2], ls[KRT_N * 2], rs[KRT_N * 2], dsu[KRT_N * 2], tot;
ll val[KRT_N * 2];
int find(int x) {
    return dsu[x] == x ? x : dsu[x] = find(dsu[x]);
}
struct KEdge {
    int u, v;
    ll w;
};
int build_kruskal_tree(int n, KEdge edges[], int m) { // 返回总点数 tot
    if (m) sort(edges, edges + m, [](KEdge a, KEdge b) { return a.w < b.w; });
    tot = n;
    iota(dsu + 1, dsu + 2 * n + 1, 1);
    fill_n(fa + 1, 2 * n, 0), fill_n(ls + 1, 2 * n, 0), fill_n(rs + 1, 2 * n, 0);
    for (int i = 0; i < m; ++i) {
        auto [u, v, w] = edges[i];
        u = find(u), v = find(v);
        if (u == v) continue; // 跨块时新建父节点记录阈值
        int cur = ++tot;
        val[cur] = w, ls[cur] = u, rs[cur] = v;
        fa[u] = fa[v] = dsu[u] = dsu[v] = cur;
    }
    return tot;
}
} // namespace KRT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
