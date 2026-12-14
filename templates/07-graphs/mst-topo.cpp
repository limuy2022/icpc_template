#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 1) Kruskal 最小生成树（1-based），连通时将权值和写入 ans
bool mst_kruskal(int n, array<long long, 3> edges[], int m, long long& ans) {
    if (m) sort(edges, edges + m, [](auto& a, auto& b) { return a[2] < b[2]; });
    static int fa[GN];
    iota(fa + 1, fa + n + 1, 1);
    function<int(int)> find = [&](int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    };
    long long sum = 0;
    int cnt = 0;
    for (int i = 0; i < m; i++) {
        auto [u, v, w] = edges[i];
        int ru = find((int)u), rv = find((int)v);
        if (ru != rv) fa[ru] = rv, sum += w, ++cnt;
    }
    if (cnt != n - 1) return false;
    ans = sum;
    return true;
}
// 拓扑序同时充当队列。出队不足 n 个点说明有环。
bool topo_sort(const Graph& g, int ord[]) {
    static int deg[GN];
    fill_n(deg + 1, g.n, 0);
    for (int i = 1; i <= g.cnt; ++i) ++deg[g.line[i].v];
    int r = 0;
    for (int i = 1; i <= g.n; ++i)
        if (!deg[i]) ord[++r] = i;
    for (int l = 1; l <= r; ++l) {
        for (int i = g.head[ord[l]]; i; i = g.line[i].next) {
            int v = g.line[i].v;
            if (!--deg[v]) ord[++r] = v;
        }
    }
    return r == g.n;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
