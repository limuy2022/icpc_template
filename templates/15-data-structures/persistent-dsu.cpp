#include <bits/stdc++.h>
using namespace std;
// 可持久化并查集（按秩合并，单次 O(log^2 n)，1-based）
constexpr int PDSU_M = 4000005;
int pdsu_n, pdsu_tot, pdsu_ls[PDSU_M], pdsu_rs[PDSU_M];
int pdsu_fa[PDSU_M], pdsu_dep[PDSU_M];
int pdsu_build(int l, int r) {
    int u = ++pdsu_tot;
    pdsu_ls[u] = pdsu_rs[u] = pdsu_dep[u] = 0;
    if (l == r) return pdsu_fa[u] = l, u;
    int mid = (l + r) >> 1;
    pdsu_ls[u] = pdsu_build(l, mid), pdsu_rs[u] = pdsu_build(mid + 1, r);
    return u;
}
int pdsu_init(int n) {
    pdsu_n = n, pdsu_tot = 0;
    return pdsu_build(1, n);
}
int pdsu_qnode(int u, int pos) {
    int l = 1, r = pdsu_n;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid)
            u = pdsu_ls[u], r = mid;
        else
            u = pdsu_rs[u], l = mid + 1;
    }
    return u;
}
int pdsu_set(int pre, int l, int r, int pos, int nf, int nd) {
    int u = ++pdsu_tot;
    pdsu_ls[u] = pdsu_ls[pre], pdsu_rs[u] = pdsu_rs[pre];
    if (l == r) return pdsu_fa[u] = nf, pdsu_dep[u] = nd, u;
    int mid = (l + r) >> 1;
    if (pos <= mid)
        pdsu_ls[u] = pdsu_set(pdsu_ls[pre], l, mid, pos, nf, nd);
    else
        pdsu_rs[u] = pdsu_set(pdsu_rs[pre], mid + 1, r, pos, nf, nd);
    return u;
}
int pdsu_find(int rt, int x) {
    while (true) {
        int u = pdsu_qnode(rt, x);
        if (pdsu_fa[u] == x) return u;
        x = pdsu_fa[u];
    }
}
bool pdsu_same(int rt, int x, int y) {
    return pdsu_fa[pdsu_find(rt, x)] == pdsu_fa[pdsu_find(rt, y)];
}
int pdsu_unite(int rt, int x, int y) {
    int ux = pdsu_find(rt, x), uy = pdsu_find(rt, y);
    int fx = pdsu_fa[ux], fy = pdsu_fa[uy];
    if (fx == fy) return rt;
    if (pdsu_dep[ux] > pdsu_dep[uy]) swap(ux, uy), swap(fx, fy);
    int nr = pdsu_set(rt, 1, pdsu_n, fx, fy, pdsu_dep[ux]);
    if (pdsu_dep[ux] == pdsu_dep[uy])
        nr = pdsu_set(nr, 1, pdsu_n, fy, fy, pdsu_dep[uy] + 1);
    return nr;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
