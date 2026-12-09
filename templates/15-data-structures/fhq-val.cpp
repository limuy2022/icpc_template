#include <bits/stdc++.h>
using namespace std;
// 无旋 Treap（权值分裂、前驱后继与值域重叠合并）
constexpr int FV_N = 200005;
int fv_ls[FV_N], fv_rs[FV_N], fv_val[FV_N], fv_sz[FV_N], fv_tot;
unsigned fv_pri[FV_N];
mt19937 fv_rng(random_device{}());
void fv_init() {
    fv_tot = 0;
}
int fv_node(int v) {
    int u = ++fv_tot;
    fv_ls[u] = fv_rs[u] = 0, fv_val[u] = v, fv_sz[u] = 1, fv_pri[u] = fv_rng();
    return u;
}
void fv_up(int u) {
    fv_sz[u] = fv_sz[fv_ls[u]] + fv_sz[fv_rs[u]] + 1;
}
void fv_split(int u, int v, int& x, int& y) { // x: <= v, y: > v
    if (!u) return void(x = y = 0);
    if (fv_val[u] <= v)
        x = u, fv_split(fv_rs[u], v, fv_rs[u], y);
    else
        y = u, fv_split(fv_ls[u], v, x, fv_ls[u]);
    fv_up(u);
}
int fv_merge(int x, int y) { // 要求 max(x) <= min(y)
    if (!x || !y) return x | y;
    if (fv_pri[x] < fv_pri[y]) return fv_rs[x] = fv_merge(fv_rs[x], y), fv_up(x), x;
    return fv_ls[y] = fv_merge(x, fv_ls[y]), fv_up(y), y;
}
int fv_merge_overlap(int x, int y) { // 值域可重叠合并，均摊 O(m log(n/m))
    if (!x || !y) return x | y;
    if (fv_pri[x] > fv_pri[y]) swap(x, y);
    int yl, yr;
    fv_split(y, fv_val[x], yl, yr);
    fv_ls[x] = fv_merge_overlap(fv_ls[x], yl);
    fv_rs[x] = fv_merge_overlap(fv_rs[x], yr);
    return fv_up(x), x;
}
void fv_insert(int& rt, int v) {
    int x, y;
    fv_split(rt, v, x, y), rt = fv_merge(fv_merge(x, fv_node(v)), y);
}
void fv_erase(int& rt, int v) { // 只删一个等于 v 的元素
    int x, y, z;
    fv_split(rt, v, x, z), fv_split(x, v - 1, x, y);
    if (y) y = fv_merge(fv_ls[y], fv_rs[y]);
    rt = fv_merge(fv_merge(x, y), z);
}
int fv_rank(int u, int v) { // 小于 v 的个数 + 1
    int r = 1;
    while (u) u = fv_val[u] < v ? (r += fv_sz[fv_ls[u]] + 1, fv_rs[u]) : fv_ls[u];
    return r;
}
int fv_kth(int u, int k) { // 1-based 第 k 小
    while (u) {
        int ls = fv_sz[fv_ls[u]];
        if (k == ls + 1) return fv_val[u];
        u = k <= ls ? fv_ls[u] : (k -= ls + 1, fv_rs[u]);
    }
    return 0;
}
int fv_pre(int u, int v) { // 严格前驱，无解 INT_MIN
    int r = INT_MIN;
    while (u) u = fv_val[u] < v ? (r = fv_val[u], fv_rs[u]) : fv_ls[u];
    return r;
}
int fv_nxt(int u, int v) { // 严格后继，无解 INT_MAX
    int r = INT_MAX;
    while (u) u = fv_val[u] > v ? (r = fv_val[u], fv_ls[u]) : fv_rs[u];
    return r;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
