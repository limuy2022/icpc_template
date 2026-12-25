#include <bits/stdc++.h>
using namespace std;
namespace FV {
// 无旋 Treap（权值分裂、前驱后继与值域重叠合并）
constexpr int FV_N = 200005;
int ls[FV_N], rs[FV_N], val[FV_N], sz[FV_N], tot;
unsigned pri[FV_N];
mt19937 rng(random_device{}());
void init() {
    tot = 0;
}
int node(int v) {
    int u = ++tot;
    ls[u] = rs[u] = 0, val[u] = v, sz[u] = 1, pri[u] = rng();
    return u;
}
void up(int u) {
    sz[u] = sz[ls[u]] + sz[rs[u]] + 1;
}
void split(int u, int v, int& x, int& y) { // x: <= v, y: > v
    if (!u) return void(x = y = 0);
    if (val[u] <= v)
        x = u, split(rs[u], v, rs[u], y);
    else
        y = u, split(ls[u], v, x, ls[u]);
    up(u);
}
int merge(int x, int y) { // 要求 max(x) <= min(y)
    if (!x || !y) return x | y;
    if (pri[x] < pri[y]) return rs[x] = merge(rs[x], y), up(x), x;
    return ls[y] = merge(x, ls[y]), up(y), y;
}
int merge_overlap(int x, int y) { // 值域可重叠合并，均摊 O(m log(n/m))
    if (!x || !y) return x | y;
    // 两树值域重叠时，按优先级选根，再用根值切开另一棵树。
    if (pri[x] > pri[y]) swap(x, y);
    int yl, yr;
    split(y, val[x], yl, yr);
    ls[x] = merge_overlap(ls[x], yl);
    rs[x] = merge_overlap(rs[x], yr);
    return up(x), x;
}
void insert(int& rt, int v) {
    int x, y;
    split(rt, v, x, y), rt = merge(merge(x, node(v)), y);
}
void erase(int& rt, int v) { // 只删一个等于 v 的元素
    int x, y, z;
    split(rt, v, x, z), v == INT_MIN ? void((y = x, x = 0)) : split(x, v - 1, x, y);
    if (y) y = merge(ls[y], rs[y]);
    rt = merge(merge(x, y), z);
}
int rnk(int u, int v) { // 小于 v 的个数 + 1
    int r = 1;
    while (u) u = val[u] < v ? (r += sz[ls[u]] + 1, rs[u]) : ls[u];
    return r;
}
int kth(int u, int k) { // 1-based 第 k 小，要求 1 <= k <= sz[u]
    while (u) {
        int leftSz = sz[ls[u]];
        if (k == leftSz + 1) return val[u];
        u = k <= leftSz ? ls[u] : (k -= leftSz + 1, rs[u]);
    }
    return 0;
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
} // namespace FV
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
