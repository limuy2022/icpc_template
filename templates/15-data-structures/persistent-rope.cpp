#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 可持久化文艺平衡树（按子树大小随机合并 + 下传先克隆儿子，支持区间复制）
constexpr int PRP_M = 4000005;
int prp_ls[PRP_M], prp_rs[PRP_M], prp_val[PRP_M], prp_sz[PRP_M], prp_tot;
ll prp_sum[PRP_M];
bool prp_rev[PRP_M];
mt19937 prp_rng(random_device{}());
void prp_init() {
    prp_tot = 0;
}
int prp_clone(int u) {
    int c = ++prp_tot;
    prp_ls[c] = prp_ls[u], prp_rs[c] = prp_rs[u], prp_val[c] = prp_val[u];
    prp_sz[c] = prp_sz[u], prp_sum[c] = prp_sum[u], prp_rev[c] = prp_rev[u];
    return c;
}
int prp_node(int v) {
    int c = ++prp_tot;
    prp_ls[c] = prp_rs[c] = 0, prp_val[c] = v, prp_sz[c] = 1;
    prp_sum[c] = v, prp_rev[c] = false;
    return c;
}
void prp_up(int u) {
    prp_sz[u] = prp_sz[prp_ls[u]] + prp_sz[prp_rs[u]] + 1;
    prp_sum[u] = prp_sum[prp_ls[u]] + prp_sum[prp_rs[u]] + prp_val[u];
}
int prp_flip(int u) { // 克隆并立刻交换儿子，不污染历史版本
    if (!u) return 0;
    int c = prp_clone(u);
    return swap(prp_ls[c], prp_rs[c]), prp_rev[c] ^= 1, c;
}
void prp_down(int u) { // 下传前必先克隆左右儿子
    if (!prp_rev[u]) return;
    if (prp_ls[u]) prp_ls[u] = prp_flip(prp_ls[u]);
    if (prp_rs[u]) prp_rs[u] = prp_flip(prp_rs[u]);
    prp_rev[u] = false;
}
void prp_split(int u, int k, int& x, int& y) { // 前 k 个放 x，其余放 y
    if (!u) return void(x = y = 0);
    int c = prp_clone(u);
    prp_down(c);
    if (prp_sz[prp_ls[c]] + 1 <= k)
        x = c, prp_split(prp_rs[c], k - prp_sz[prp_ls[c]] - 1, prp_rs[c], y);
    else
        y = c, prp_split(prp_ls[c], k, x, prp_ls[c]);
    prp_up(c);
}
int prp_merge(int x, int y) { // 按 sz 比例随机选根，复制共享子树不退化
    if (!x || !y) return x | y;
    if (prp_rng() % (prp_sz[x] + prp_sz[y]) < (unsigned)prp_sz[x]) {
        int c = prp_clone(x);
        return prp_down(c), prp_rs[c] = prp_merge(prp_rs[c], y), prp_up(c), c;
    }
    int c = prp_clone(y);
    return prp_down(c), prp_ls[c] = prp_merge(x, prp_ls[c]), prp_up(c), c;
}
int prp_insert(int rt, int p, int v) { // 第 p 个后插入 v（p=0 插开头）
    int x, y;
    return prp_split(rt, p, x, y), prp_merge(prp_merge(x, prp_node(v)), y);
}
int prp_erase(int rt, int p) { // 删除第 p 个元素
    int a, b, c;
    return prp_split(rt, p, a, c), prp_split(a, p - 1, a, b), prp_merge(a, c);
}
int prp_reverse(int rt, int l, int r) { // 1-based 翻转区间 [l, r]
    int a, b, c;
    prp_split(rt, r, a, c), prp_split(a, l - 1, a, b);
    return prp_merge(prp_merge(a, prp_flip(b)), c);
}
ll prp_query(int rt, int l, int r) { // 1-based 查询 [l, r] 区间和
    int a, b, c;
    return prp_split(rt, r, a, c), prp_split(a, l - 1, a, b), prp_sum[b];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
