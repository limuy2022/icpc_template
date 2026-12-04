#include <bits/stdc++.h>
using namespace std;
// 无旋 Treap（文艺平衡树：支持按位置分裂合并与区间翻转）
constexpr int FHQ_N = 200005;
int fhq_ls[FHQ_N], fhq_rs[FHQ_N], fhq_val[FHQ_N], fhq_sz[FHQ_N];
unsigned fhq_pri[FHQ_N];
bool fhq_rev[FHQ_N];
int fhq_tot, fhq_root;
mt19937 fhq_rng(random_device{}());
void fhq_init() {
    fhq_tot = fhq_root = 0;
}
int fhq_node(int v) {
    int u = ++fhq_tot;
    fhq_ls[u] = fhq_rs[u] = 0, fhq_val[u] = v, fhq_sz[u] = 1;
    fhq_pri[u] = fhq_rng(), fhq_rev[u] = false;
    return u;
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
    if (fhq_sz[fhq_ls[u]] + 1 <= k) {
        x = u;
        fhq_split(fhq_rs[u], k - fhq_sz[fhq_ls[u]] - 1, fhq_rs[u], y);
    } else {
        y = u;
        fhq_split(fhq_ls[u], k, x, fhq_ls[u]);
    }
    fhq_pushup(u);
}
int fhq_merge(int x, int y) {
    if (!x || !y) return x | y;
    if (fhq_pri[x] < fhq_pri[y]) {
        fhq_pushdown(x);
        fhq_rs[x] = fhq_merge(fhq_rs[x], y);
        return fhq_pushup(x), x;
    }
    fhq_pushdown(y);
    fhq_ls[y] = fhq_merge(x, fhq_ls[y]);
    return fhq_pushup(y), y;
}
void fhq_reverse(int l, int r) { // 1-based 翻转区间 [l, r]
    int a, b, c;
    fhq_split(fhq_root, r, a, c);
    fhq_split(a, l - 1, a, b);
    fhq_rev[b] ^= 1;
    fhq_root = fhq_merge(fhq_merge(a, b), c);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
