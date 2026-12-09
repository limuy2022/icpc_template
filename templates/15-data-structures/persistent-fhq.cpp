#include <bits/stdc++.h>
using namespace std;
// 可持久化无旋 Treap（权值版：历史版本插入、删除与只读查询）
constexpr int PFHQ_M = 4000005;
int pfhq_ls[PFHQ_M], pfhq_rs[PFHQ_M], pfhq_val[PFHQ_M], pfhq_sz[PFHQ_M], pfhq_tot;
unsigned pfhq_pri[PFHQ_M];
mt19937 pfhq_rng(random_device{}());
void pfhq_init() {
    pfhq_tot = 0;
}
int pfhq_clone(int u) {
    int c = ++pfhq_tot;
    pfhq_ls[c] = pfhq_ls[u], pfhq_rs[c] = pfhq_rs[u];
    pfhq_val[c] = pfhq_val[u], pfhq_sz[c] = pfhq_sz[u], pfhq_pri[c] = pfhq_pri[u];
    return c;
}
int pfhq_node(int v) {
    int c = ++pfhq_tot;
    pfhq_ls[c] = pfhq_rs[c] = 0, pfhq_val[c] = v, pfhq_sz[c] = 1;
    pfhq_pri[c] = pfhq_rng();
    return c;
}
void pfhq_up(int u) {
    pfhq_sz[u] = pfhq_sz[pfhq_ls[u]] + pfhq_sz[pfhq_rs[u]] + 1;
}
void pfhq_split(int u, int v, int& x, int& y) { // x: <= v, y: > v
    if (!u) return void(x = y = 0);
    int c = pfhq_clone(u);
    if (pfhq_val[c] <= v)
        x = c, pfhq_split(pfhq_rs[c], v, pfhq_rs[c], y);
    else
        y = c, pfhq_split(pfhq_ls[c], v, x, pfhq_ls[c]);
    pfhq_up(c);
}
int pfhq_merge(int x, int y) {
    if (!x || !y) return x | y;
    if (pfhq_pri[x] < pfhq_pri[y]) {
        int c = pfhq_clone(x);
        return pfhq_rs[c] = pfhq_merge(pfhq_rs[c], y), pfhq_up(c), c;
    }
    int c = pfhq_clone(y);
    return pfhq_ls[c] = pfhq_merge(x, pfhq_ls[c]), pfhq_up(c), c;
}
int pfhq_insert(int rt, int v) {
    int x, y;
    pfhq_split(rt, v, x, y);
    return pfhq_merge(pfhq_merge(x, pfhq_node(v)), y);
}
int pfhq_erase(int rt, int v) {
    int x, y, z;
    pfhq_split(rt, v, x, z), pfhq_split(x, v - 1, x, y);
    if (y) y = pfhq_merge(pfhq_ls[y], pfhq_rs[y]);
    return pfhq_merge(pfhq_merge(x, y), z);
}
int pfhq_kth(int u, int k) { // 只读查询（不 clone）
    while (u) {
        int ls = pfhq_sz[pfhq_ls[u]];
        if (k == ls + 1) return pfhq_val[u];
        u = k <= ls ? pfhq_ls[u] : (k -= ls + 1, pfhq_rs[u]);
    }
    return 0;
}
int pfhq_rank(int u, int v) { // 小于 v 的个数 + 1
    int r = 1;
    while (u)
        u = pfhq_val[u] < v ? (r += pfhq_sz[pfhq_ls[u]] + 1, pfhq_rs[u]) : pfhq_ls[u];
    return r;
}
int pfhq_pre(int u, int v) { // 严格前驱，无解 INT_MIN
    int r = INT_MIN;
    while (u) u = pfhq_val[u] < v ? (r = pfhq_val[u], pfhq_rs[u]) : pfhq_ls[u];
    return r;
}
int pfhq_nxt(int u, int v) { // 严格后继，无解 INT_MAX
    int r = INT_MAX;
    while (u) u = pfhq_val[u] > v ? (r = pfhq_val[u], pfhq_ls[u]) : pfhq_rs[u];
    return r;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
