#include <bits/stdc++.h>
using namespace std;
namespace SPL {
// Splay 树（插入、删除、排名、第 k 小，均摊 O(log n)）
constexpr int SPL_N = 200005;
int ch[SPL_N][2], fa[SPL_N], val[SPL_N], cnt[SPL_N], sz[SPL_N];
int rt, tot;
void init() {
    rt = tot = 0;
}
int dir(int x) {
    return ch[fa[x]][1] == x;
}
void up(int x) {
    sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + cnt[x];
}
void rot(int x) {
    int y = fa[x], z = fa[y], k = dir(x);
    if (z) ch[z][dir(y)] = x;
    fa[x] = z, ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y, fa[y] = x, up(y), up(x);
}
void splay(int x, int goal = 0) {
    while (fa[x] != goal) {
        int y = fa[x], z = fa[y];
        // 同向先旋父节点，异向先旋自己，再把 x 向上旋一次。
        if (z != goal) rot(dir(x) == dir(y) ? y : x);
        rot(x);
    }
    if (!goal) rt = x;
}
void insert(int v) {
    int u = rt, f = 0;
    while (u && val[u] != v) f = u, u = ch[u][v > val[u]];
    if (u)
        ++cnt[u], up(u);
    else {
        u = ++tot, ch[u][0] = ch[u][1] = 0, fa[u] = f;
        val[u] = v, cnt[u] = sz[u] = 1;
        if (f) ch[f][v > val[f]] = u;
    }
    splay(u);
}
void find(int v) {
    int u = rt;
    if (!u) return;
    while (ch[u][v > val[u]] && v != val[u]) u = ch[u][v > val[u]];
    splay(u);
}
int rnk(int v) {
    find(v);
    if (!rt) return 1;
    return sz[ch[rt][0]] + (val[rt] < v ? cnt[rt] : 0) + 1;
}
int kth(int k) { // 越界返回 INT_MIN
    if (k <= 0 || k > sz[rt]) return INT_MIN;
    int u = rt;
    while (true) {
        int ls = sz[ch[u][0]];
        if (k <= ls)
            u = ch[u][0];
        else if (k <= ls + cnt[u])
            return splay(u), val[u];
        else
            k -= ls + cnt[u], u = ch[u][1];
    }
}
void erase(int v) {
    find(v);
    if (!rt || val[rt] != v) return;
    if (cnt[rt] > 1) return --cnt[rt], up(rt);
    int l = ch[rt][0], r = ch[rt][1];
    if (!l || !r) return void(fa[rt = l | r] = 0);
    int p = l;
    while (ch[p][1]) p = ch[p][1];
    splay(p, rt);
    ch[p][1] = r, fa[r] = p, fa[p] = 0, rt = p, up(p);
}
} // namespace SPL
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
