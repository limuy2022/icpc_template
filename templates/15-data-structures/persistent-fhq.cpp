#include <bits/stdc++.h>
using namespace std;
namespace PFHQ {
// 可持久化无旋 Treap（权值版：历史版本插入、删除与只读查询）
constexpr int PFHQ_M = 4000005;
int ls[PFHQ_M], rs[PFHQ_M], val[PFHQ_M], sz[PFHQ_M], tot;
unsigned pri[PFHQ_M];
mt19937 rng(random_device{}());
void init() {
    tot = 0;
}
int clone(int u) {
    int c = ++tot;
    ls[c] = ls[u], rs[c] = rs[u];
    val[c] = val[u], sz[c] = sz[u], pri[c] = pri[u];
    return c;
}
int node(int v) {
    int c = ++tot;
    ls[c] = rs[c] = 0, val[c] = v, sz[c] = 1;
    pri[c] = rng();
    return c;
}
void up(int u) {
    sz[u] = sz[ls[u]] + sz[rs[u]] + 1;
}
void split(int u, int v, int& x, int& y) { // x: <= v, y: > v
    if (!u) return void(x = y = 0);
    // 只复制即将改动的路径，未改动的子树仍与旧版本共享。
    int c = clone(u);
    if (val[c] <= v)
        x = c, split(rs[c], v, rs[c], y);
    else
        y = c, split(ls[c], v, x, ls[c]);
    up(c);
}
int merge(int x, int y) {
    if (!x || !y) return x | y;
    if (pri[x] < pri[y]) {
        int c = clone(x);
        return rs[c] = merge(rs[c], y), up(c), c;
    }
    int c = clone(y);
    return ls[c] = merge(x, ls[c]), up(c), c;
}
int insert(int rt, int v) {
    int x, y;
    split(rt, v, x, y);
    return merge(merge(x, node(v)), y);
}
int erase(int rt, int v) {
    int x, y, z;
    split(rt, v, x, z), v == INT_MIN ? void((y = x, x = 0)) : split(x, v - 1, x, y);
    if (y) y = merge(ls[y], rs[y]);
    return merge(merge(x, y), z);
}
int kth(int u, int k) { // 只读查询（不 clone）
    while (u) {
        int leftSz = sz[ls[u]];
        if (k == leftSz + 1) return val[u];
        u = k <= leftSz ? ls[u] : (k -= leftSz + 1, rs[u]);
    }
    return 0;
}
int rnk(int u, int v) { // 小于 v 的个数 + 1
    int r = 1;
    while (u) u = val[u] < v ? (r += sz[ls[u]] + 1, rs[u]) : ls[u];
    return r;
}
int pre(int u, int v) { // 严格前驱，无解 INT_MIN
    int r = INT_MIN;
    while (u) u = val[u] < v ? (r = val[u], rs[u]) : ls[u];
    return r;
}
int nxt(int u, int v) { // 严格后继，无解 INT_MAX
    int r = INT_MAX;
    while (u) u = val[u] > v ? (r = val[u], ls[u]) : rs[u];
    return r;
}
} // namespace PFHQ
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
