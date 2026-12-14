#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
namespace PRP {
// 可持久化文艺平衡树（按子树大小随机合并 + 下传先克隆儿子，支持区间复制）
constexpr int PRP_M = 4000005;
int ls[PRP_M], rs[PRP_M], val[PRP_M], sz[PRP_M], tot;
ll sum[PRP_M];
bool rev[PRP_M];
mt19937 rng(random_device{}());
void init() {
    tot = 0;
}
int clone(int u) {
    int c = ++tot;
    ls[c] = ls[u], rs[c] = rs[u], val[c] = val[u];
    sz[c] = sz[u], sum[c] = sum[u], rev[c] = rev[u];
    return c;
}
int node(int v) {
    int c = ++tot;
    ls[c] = rs[c] = 0, val[c] = v, sz[c] = 1;
    sum[c] = v, rev[c] = false;
    return c;
}
void up(int u) {
    sz[u] = sz[ls[u]] + sz[rs[u]] + 1;
    sum[u] = sum[ls[u]] + sum[rs[u]] + val[u];
}
int flip(int u) { // 克隆并立刻交换儿子，不污染历史版本
    if (!u) return 0;
    int c = clone(u);
    return swap(ls[c], rs[c]), rev[c] ^= 1, c;
}
void down(int u) { // 下传前必先克隆左右儿子
    if (!rev[u]) return;
    if (ls[u]) ls[u] = flip(ls[u]);
    if (rs[u]) rs[u] = flip(rs[u]);
    rev[u] = false;
}
void split(int u, int k, int& x, int& y) { // 前 k 个放 x，其余放 y
    if (!u) return void(x = y = 0);
    int c = clone(u);
    down(c);
    if (sz[ls[c]] + 1 <= k)
        x = c, split(rs[c], k - sz[ls[c]] - 1, rs[c], y);
    else
        y = c, split(ls[c], k, x, ls[c]);
    up(c);
}
int merge(int x, int y) { // 按 sz 比例随机选根，复制共享子树不退化
    if (!x || !y) return x | y;
    if (rng() % (sz[x] + sz[y]) < (unsigned)sz[x]) {
        int c = clone(x);
        return down(c), rs[c] = merge(rs[c], y), up(c), c;
    }
    int c = clone(y);
    return down(c), ls[c] = merge(x, ls[c]), up(c), c;
}
int insert(int rt, int p, int v) { // 第 p 个后插入 v（p=0 插开头）
    int x, y;
    return split(rt, p, x, y), merge(merge(x, node(v)), y);
}
int erase(int rt, int p) { // 删除第 p 个元素
    int a, b, c;
    return split(rt, p, a, c), split(a, p - 1, a, b), merge(a, c);
}
int flip_range(int rt, int l, int r) { // 1-based 翻转区间 [l, r]
    int a, b, c;
    split(rt, r, a, c), split(a, l - 1, a, b);
    return merge(merge(a, flip(b)), c);
}
ll query(int rt, int l, int r) { // 1-based 查询 [l, r] 区间和
    int a, b, c;
    // 查询也调用可持久化分裂，会分配新节点，估容量时要计入。
    return split(rt, r, a, c), split(a, l - 1, a, b), sum[b];
}
} // namespace PRP
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
