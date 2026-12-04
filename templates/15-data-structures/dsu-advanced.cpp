#include <bits/stdc++.h>
using namespace std;
// 带权并查集（pot[x] - pot[root] = wdsu_d[x]，1-based）
constexpr int WDSU_N = 200005;
int wdsu_fa[WDSU_N];
long long wdsu_d[WDSU_N];
void wdsu_init(int n) {
    iota(wdsu_fa + 1, wdsu_fa + n + 1, 1);
    fill_n(wdsu_d + 1, n, 0);
}
int wdsu_find(int x) {
    if (wdsu_fa[x] == x) return x;
    int r = wdsu_find(wdsu_fa[x]);
    wdsu_d[x] += wdsu_d[wdsu_fa[x]];
    return wdsu_fa[x] = r;
}
bool wdsu_unite(int x, int y, long long w) { // pot[x] - pot[y] == w
    int rx = wdsu_find(x), ry = wdsu_find(y);
    if (rx == ry) return wdsu_d[x] - wdsu_d[y] == w;
    wdsu_fa[rx] = ry, wdsu_d[rx] = w + wdsu_d[y] - wdsu_d[x];
    return true;
}
// 可撤销并查集（按秩合并，不路径压缩，1-based）
constexpr int RDSU_N = 200005;
int rdsu_fa[RDSU_N], rdsu_sz[RDSU_N], rdsu_comps;
pair<int, int> rdsu_st[RDSU_N];
int rdsu_top;
void rdsu_init(int n) {
    iota(rdsu_fa + 1, rdsu_fa + n + 1, 1);
    fill_n(rdsu_sz + 1, n, 1);
    rdsu_comps = n, rdsu_top = 0;
}
int rdsu_find(int x) {
    while (rdsu_fa[x] != x) x = rdsu_fa[x];
    return x;
}
bool rdsu_unite(int x, int y) {
    x = rdsu_find(x), y = rdsu_find(y);
    if (x == y) return false;
    if (rdsu_sz[x] < rdsu_sz[y]) swap(x, y);
    rdsu_st[rdsu_top++] = {y, rdsu_sz[y]};
    rdsu_fa[y] = x, rdsu_sz[x] += rdsu_sz[y], --rdsu_comps;
    return true;
}
void rdsu_rollback(int snap) {
    while (rdsu_top > snap) {
        auto [y, osz] = rdsu_st[--rdsu_top];
        rdsu_sz[rdsu_fa[y]] -= osz, rdsu_fa[y] = y, ++rdsu_comps;
    }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
