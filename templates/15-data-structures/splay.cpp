#include <bits/stdc++.h>
using namespace std;
// Splay 树（插入、删除、排名、第 k 小，均摊 O(log n)）
constexpr int SPL_N = 200005;
int spl_ch[SPL_N][2], spl_fa[SPL_N], spl_val[SPL_N], spl_cnt[SPL_N], spl_sz[SPL_N];
int spl_rt, spl_tot;
void spl_init() {
    spl_rt = spl_tot = 0;
}
int spl_dir(int x) {
    return spl_ch[spl_fa[x]][1] == x;
}
void spl_up(int x) {
    spl_sz[x] = spl_sz[spl_ch[x][0]] + spl_sz[spl_ch[x][1]] + spl_cnt[x];
}
void spl_rot(int x) {
    int y = spl_fa[x], z = spl_fa[y], k = spl_dir(x);
    if (z) spl_ch[z][spl_dir(y)] = x;
    spl_fa[x] = z, spl_ch[y][k] = spl_ch[x][k ^ 1];
    if (spl_ch[x][k ^ 1]) spl_fa[spl_ch[x][k ^ 1]] = y;
    spl_ch[x][k ^ 1] = y, spl_fa[y] = x, spl_up(y), spl_up(x);
}
void spl_splay(int x, int goal = 0) {
    while (spl_fa[x] != goal) {
        int y = spl_fa[x], z = spl_fa[y];
        if (z != goal) spl_rot(spl_dir(x) == spl_dir(y) ? y : x);
        spl_rot(x);
    }
    if (!goal) spl_rt = x;
}
void spl_insert(int v) {
    int u = spl_rt, f = 0;
    while (u && spl_val[u] != v) f = u, u = spl_ch[u][v > spl_val[u]];
    if (u)
        ++spl_cnt[u];
    else {
        u = ++spl_tot, spl_ch[u][0] = spl_ch[u][1] = 0, spl_fa[u] = f;
        spl_val[u] = v, spl_cnt[u] = spl_sz[u] = 1;
        if (f) spl_ch[f][v > spl_val[f]] = u;
    }
    spl_splay(u);
}
void spl_find(int v) {
    int u = spl_rt;
    if (!u) return;
    while (spl_ch[u][v > spl_val[u]] && v != spl_val[u]) u = spl_ch[u][v > spl_val[u]];
    spl_splay(u);
}
int spl_rank(int v) {
    spl_find(v);
    if (!spl_rt) return 1;
    return spl_sz[spl_ch[spl_rt][0]] + (spl_val[spl_rt] < v ? spl_cnt[spl_rt] : 0) + 1;
}
int spl_kth(int k) {
    int u = spl_rt;
    while (true) {
        int ls = spl_sz[spl_ch[u][0]];
        if (k <= ls)
            u = spl_ch[u][0];
        else if (k <= ls + spl_cnt[u])
            return spl_splay(u), spl_val[u];
        else
            k -= ls + spl_cnt[u], u = spl_ch[u][1];
    }
}
void spl_erase(int v) {
    spl_find(v);
    if (!spl_rt || spl_val[spl_rt] != v) return;
    if (spl_cnt[spl_rt] > 1) return --spl_cnt[spl_rt], spl_up(spl_rt);
    int l = spl_ch[spl_rt][0], r = spl_ch[spl_rt][1];
    if (!l || !r) return void(spl_fa[spl_rt = l | r] = 0);
    int p = l;
    while (spl_ch[p][1]) p = spl_ch[p][1];
    spl_splay(p, spl_rt);
    spl_ch[p][1] = r, spl_fa[r] = p, spl_fa[p] = 0, spl_rt = p, spl_up(p);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
