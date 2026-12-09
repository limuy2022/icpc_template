#include <bits/stdc++.h>
using namespace std;
// 无旋 Treap（维护 fa 指针，支持带翻转标记反查节点当前位置）
constexpr int FP_N = 200005;
int fp_ls[FP_N], fp_rs[FP_N], fp_fa[FP_N], fp_val[FP_N], fp_sz[FP_N];
unsigned fp_pri[FP_N];
bool fp_rev[FP_N];
int fp_tot, fp_root;
mt19937 fp_rng(random_device{}());
void fp_init() {
    fp_tot = fp_root = fp_fa[0] = 0;
}
int fp_node(int v) {
    int u = ++fp_tot;
    fp_ls[u] = fp_rs[u] = fp_fa[u] = 0, fp_val[u] = v, fp_sz[u] = 1;
    fp_pri[u] = fp_rng(), fp_rev[u] = false;
    return u;
}
void fp_up(int u) {
    fp_sz[u] = fp_sz[fp_ls[u]] + fp_sz[fp_rs[u]] + 1;
    if (fp_ls[u]) fp_fa[fp_ls[u]] = u;
    if (fp_rs[u]) fp_fa[fp_rs[u]] = u;
}
void fp_down(int u) {
    if (!fp_rev[u]) return;
    swap(fp_ls[u], fp_rs[u]);
    if (fp_ls[u]) fp_rev[fp_ls[u]] ^= 1;
    if (fp_rs[u]) fp_rev[fp_rs[u]] ^= 1;
    fp_rev[u] = false;
}
void fp_split(int u, int k, int& x, int& y) { // 前 k 个放 x，其余放 y
    if (!u) return void(x = y = 0);
    fp_down(u);
    if (fp_sz[fp_ls[u]] + 1 <= k)
        x = u, fp_split(fp_rs[u], k - fp_sz[fp_ls[u]] - 1, fp_rs[u], y);
    else
        y = u, fp_split(fp_ls[u], k, x, fp_ls[u]);
    fp_up(u);
    fp_fa[x] = fp_fa[y] = 0;
}
int fp_merge(int x, int y) {
    if (!x || !y) return x | y;
    if (fp_pri[x] < fp_pri[y])
        return fp_down(x), fp_rs[x] = fp_merge(fp_rs[x], y), fp_up(x), x;
    return fp_down(y), fp_ls[y] = fp_merge(x, fp_ls[y]), fp_up(y), y;
}
void fp_reverse(int l, int r) { // 1-based 翻转区间 [l, r]
    int a, b, c;
    fp_split(fp_root, r, a, c), fp_split(a, l - 1, a, b);
    if (b) fp_rev[b] ^= 1;
    fp_root = fp_merge(fp_merge(a, b), c);
}
int fp_pos(int u) { // 反查节点 u 当前 1-based 排名
    static int stk[FP_N];
    int top = 0;
    for (int p = u; p; p = fp_fa[p]) stk[top++] = p;
    while (top) fp_down(stk[--top]);
    int res = fp_sz[fp_ls[u]] + 1;
    for (int p = u; fp_fa[p]; p = fp_fa[p])
        if (fp_rs[fp_fa[p]] == p) res += fp_sz[fp_ls[fp_fa[p]]] + 1;
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
