#include <bits/stdc++.h>
using namespace std;
namespace FHQ {
// 无旋 Treap（文艺平衡树：O(n) 建树、区间翻转、剪切平移、垃圾回收）
constexpr int FHQ_N = 200005;
int ls[FHQ_N], rs[FHQ_N], val[FHQ_N], sz[FHQ_N];
int bin[FHQ_N], binTop, tot, root;
unsigned pri[FHQ_N];
bool rev[FHQ_N];
mt19937 rng(random_device{}());
void init() {
    tot = root = binTop = 0;
}
int node(int v) {
    int u = binTop ? bin[--binTop] : ++tot;
    ls[u] = rs[u] = 0, val[u] = v, sz[u] = 1;
    pri[u] = rng(), rev[u] = false;
    return u;
}
void recycle(int u) { // 回收单点或整棵子树
    if (!u) return;
    recycle(ls[u]), recycle(rs[u]), bin[binTop++] = u;
}
void pushup(int u) {
    sz[u] = sz[ls[u]] + sz[rs[u]] + 1;
}
void pushdown(int u) {
    if (!rev[u]) return;
    swap(ls[u], rs[u]);
    if (ls[u]) rev[ls[u]] ^= 1;
    if (rs[u]) rev[rs[u]] ^= 1;
    rev[u] = false;
}
void split(int u, int k, int& x, int& y) { // 前 k 个放 x，其余放 y
    if (!u) return void(x = y = 0);
    pushdown(u);
    if (sz[ls[u]] + 1 <= k)
        x = u, split(rs[u], k - sz[ls[u]] - 1, rs[u], y);
    else
        y = u, split(ls[u], k, x, ls[u]);
    pushup(u);
}
int merge(int x, int y) {
    if (!x || !y) return x | y;
    if (pri[x] < pri[y]) return pushdown(x), rs[x] = merge(rs[x], y), pushup(x), x;
    return pushdown(y), ls[y] = merge(x, ls[y]), pushup(y), y;
}
int build(const int* a, int n) { // O(n) 笛卡尔树建树（1-based a[1..n]）
    static int stk[FHQ_N];
    int top = 0;
    // 单调栈维护笛卡尔树右链，弹出时子树已定，可以计算大小。
    for (int i = 1; i <= n; ++i) {
        int u = node(a[i]), last = 0;
        while (top && pri[stk[top - 1]] > pri[u]) last = stk[--top], pushup(last);
        ls[u] = last;
        if (top) rs[stk[top - 1]] = u;
        stk[top++] = u;
    }
    while (top) pushup(stk[--top]);
    return n ? stk[0] : 0;
}
void flip_range(int l, int r) { // 1-based 翻转区间 [l, r]
    int a, b, c;
    split(root, r, a, c), split(a, l - 1, a, b);
    if (b) rev[b] ^= 1;
    root = merge(merge(a, b), c);
}
void move(int l, int r, int p) { // 剪切 [l, r] 插到剩余序列第 p 个后
    int a, b, c, d;
    split(root, r, a, c), split(a, l - 1, a, b);
    split(merge(a, c), p, a, d);
    root = merge(merge(a, b), d);
}
} // namespace FHQ
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
