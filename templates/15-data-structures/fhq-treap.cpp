#include <bits/stdc++.h>
using namespace std;
// 无旋 Treap（文艺平衡树：O(n) 建树、区间翻转、剪切平移、垃圾回收）
constexpr int FHQ_N = 200005;
int fhq_ls[FHQ_N], fhq_rs[FHQ_N], fhq_val[FHQ_N], fhq_sz[FHQ_N];
int fhq_bin[FHQ_N], fhq_top, fhq_tot, fhq_root;
unsigned fhq_pri[FHQ_N];
bool fhq_rev[FHQ_N];
mt19937 fhq_rng(random_device{}());
void fhq_init() {
    fhq_tot = fhq_root = fhq_top = 0;
}
int fhq_node(int v) {
    int u = fhq_top ? fhq_bin[--fhq_top] : ++fhq_tot;
    fhq_ls[u] = fhq_rs[u] = 0, fhq_val[u] = v, fhq_sz[u] = 1;
    fhq_pri[u] = fhq_rng(), fhq_rev[u] = false;
    return u;
}
void fhq_recycle(int u) { // 回收单点或整棵子树
    if (!u) return;
    fhq_recycle(fhq_ls[u]), fhq_recycle(fhq_rs[u]), fhq_bin[fhq_top++] = u;
}
void fhq_pushup(int u) {
    fhq_sz[u] = fhq_sz[fhq_ls[u]] + fhq_sz[fhq_rs[u]] + 1;
}
void fhq_pushdown(int u) {
    if (!fhq_rev[u]) return;
    swap(fhq_ls[u], fhq_rs[u]);
    if (fhq_ls[u]) fhq_rev[fhq_ls[u]] ^= 1;
    if (fhq_rs[u]) fhq_rev[fhq_rs[u]] ^= 1;
    fhq_rev[u] = false;
}
void fhq_split(int u, int k, int& x, int& y) { // 前 k 个放 x，其余放 y
    if (!u) return void(x = y = 0);
    fhq_pushdown(u);
    if (fhq_sz[fhq_ls[u]] + 1 <= k)
        x = u, fhq_split(fhq_rs[u], k - fhq_sz[fhq_ls[u]] - 1, fhq_rs[u], y);
    else
        y = u, fhq_split(fhq_ls[u], k, x, fhq_ls[u]);
    fhq_pushup(u);
}
int fhq_merge(int x, int y) {
    if (!x || !y) return x | y;
    if (fhq_pri[x] < fhq_pri[y])
        return fhq_pushdown(x), fhq_rs[x] = fhq_merge(fhq_rs[x], y), fhq_pushup(x), x;
    return fhq_pushdown(y), fhq_ls[y] = fhq_merge(x, fhq_ls[y]), fhq_pushup(y), y;
}
int fhq_build(const int* a, int n) { // O(n) 笛卡尔树建树（1-based a[1..n]）
    static int stk[FHQ_N];
    int top = 0;
    for (int i = 1; i <= n; ++i) {
        int u = fhq_node(a[i]), last = 0;
        while (top && fhq_pri[stk[top - 1]] > fhq_pri[u])
            last = stk[--top], fhq_pushup(last);
        fhq_ls[u] = last;
        if (top) fhq_rs[stk[top - 1]] = u;
        stk[top++] = u;
    }
    while (top) fhq_pushup(stk[--top]);
    return n ? stk[0] : 0;
}
void fhq_reverse(int l, int r) { // 1-based 翻转区间 [l, r]
    int a, b, c;
    fhq_split(fhq_root, r, a, c), fhq_split(a, l - 1, a, b);
    if (b) fhq_rev[b] ^= 1;
    fhq_root = fhq_merge(fhq_merge(a, b), c);
}
void fhq_move(int l, int r, int p) { // 剪切 [l, r] 插到剩余序列第 p 个后
    int a, b, c, d;
    fhq_split(fhq_root, r, a, c), fhq_split(a, l - 1, a, b);
    fhq_split(fhq_merge(a, c), p, a, d);
    fhq_root = fhq_merge(fhq_merge(a, b), d);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
