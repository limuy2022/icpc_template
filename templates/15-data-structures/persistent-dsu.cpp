#include <bits/stdc++.h>
using namespace std;
namespace PDSU {
// 可持久化并查集（按秩合并，单次 O(log^2 n)，1-based）
constexpr int PDSU_M = 4000005;
int N, tot, ls[PDSU_M], rs[PDSU_M];
int fa[PDSU_M], dep[PDSU_M];
int build(int l, int r) {
    int u = ++tot;
    ls[u] = rs[u] = dep[u] = 0;
    if (l == r) return fa[u] = l, u;
    int mid = (l + r) >> 1;
    ls[u] = build(l, mid), rs[u] = build(mid + 1, r);
    return u;
}
int init(int n) {
    N = n, tot = 0;
    return build(1, n);
}
int qnode(int u, int pos) {
    int l = 1, r = N;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid)
            u = ls[u], r = mid;
        else
            u = rs[u], l = mid + 1;
    }
    return u;
}
int set(int pre, int l, int r, int pos, int nf, int nd) {
    int u = ++tot;
    ls[u] = ls[pre], rs[u] = rs[pre];
    if (l == r) return fa[u] = nf, dep[u] = nd, u;
    int mid = (l + r) >> 1;
    if (pos <= mid)
        ls[u] = set(ls[pre], l, mid, pos, nf, nd);
    else
        rs[u] = set(rs[pre], mid + 1, r, pos, nf, nd);
    return u;
}
int find(int rt, int x) {
    // 沿父链只读查询，按秩合并限制深度，避免压缩路径改写旧版本。
    while (true) {
        int u = qnode(rt, x);
        if (fa[u] == x) return u;
        x = fa[u];
    }
}
bool same(int rt, int x, int y) {
    return fa[find(rt, x)] == fa[find(rt, y)];
}
int unite(int rt, int x, int y) {
    int ux = find(rt, x), uy = find(rt, y);
    int fx = fa[ux], fy = fa[uy];
    if (fx == fy) return rt;
    if (dep[ux] > dep[uy]) swap(ux, uy), swap(fx, fy);
    int nr = set(rt, 1, N, fx, fy, dep[ux]);
    if (dep[ux] == dep[uy]) nr = set(nr, 1, N, fy, fy, dep[uy] + 1);
    return nr;
}
} // namespace PDSU
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
