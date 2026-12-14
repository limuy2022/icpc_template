#include <bits/stdc++.h>
using namespace std;
namespace FP {
// 无旋 Treap（维护 fa 指针，支持带翻转标记反查节点当前位置）
constexpr int FP_N = 200005;
int ls[FP_N], rs[FP_N], fa[FP_N], val[FP_N], sz[FP_N];
unsigned pri[FP_N];
bool rev[FP_N];
int tot, root;
mt19937 rng(random_device{}());
void init() {
    tot = root = fa[0] = 0;
}
int node(int v) {
    int u = ++tot;
    ls[u] = rs[u] = fa[u] = 0, val[u] = v, sz[u] = 1;
    pri[u] = rng(), rev[u] = false;
    return u;
}
void up(int u) {
    sz[u] = sz[ls[u]] + sz[rs[u]] + 1;
    if (ls[u]) fa[ls[u]] = u;
    if (rs[u]) fa[rs[u]] = u;
}
void down(int u) {
    if (!rev[u]) return;
    swap(ls[u], rs[u]);
    if (ls[u]) rev[ls[u]] ^= 1;
    if (rs[u]) rev[rs[u]] ^= 1;
    rev[u] = false;
}
void split(int u, int k, int& x, int& y) { // 前 k 个放 x，其余放 y
    if (!u) return void(x = y = 0);
    down(u);
    if (sz[ls[u]] + 1 <= k)
        x = u, split(rs[u], k - sz[ls[u]] - 1, rs[u], y);
    else
        y = u, split(ls[u], k, x, ls[u]);
    up(u);
    fa[x] = fa[y] = 0;
}
int merge(int x, int y) {
    if (!x || !y) return x | y;
    if (pri[x] < pri[y]) return down(x), rs[x] = merge(rs[x], y), up(x), x;
    return down(y), ls[y] = merge(x, ls[y]), up(y), y;
}
void flip_range(int l, int r) { // 1-based 翻转区间 [l, r]
    int a, b, c;
    split(root, r, a, c), split(a, l - 1, a, b);
    if (b) rev[b] ^= 1;
    root = merge(merge(a, b), c);
}
int pos(int u) { // 反查节点 u 当前 1-based 排名
    static int stk[FP_N];
    int top = 0;
    // 先从根向下推完翻转标记，再沿父链判断自己在左边还是右边。
    for (int p = u; p; p = fa[p]) stk[top++] = p;
    while (top) down(stk[--top]);
    int res = sz[ls[u]] + 1;
    for (int p = u; fa[p]; p = fa[p])
        if (rs[fa[p]] == p) res += sz[ls[fa[p]]] + 1;
    return res;
}
} // namespace FP
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
