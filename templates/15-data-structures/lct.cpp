#include <bits/stdc++.h>
using namespace std;
// Link Cut Tree（动态树：连边、删边、改点权、链上异或和，1-based）
constexpr int LCT_N = 200005;
int lct_ch[LCT_N][2], lct_fa[LCT_N], lct_val[LCT_N], lct_xs[LCT_N];
bool lct_rev[LCT_N];
void lct_init(int n) {
    for (int i = 1; i <= n; ++i)
        lct_ch[i][0] = lct_ch[i][1] = lct_fa[i] = lct_val[i] = lct_xs[i] = 0,
        lct_rev[i] = false;
}
bool lct_isroot(int x) {
    return lct_ch[lct_fa[x]][0] != x && lct_ch[lct_fa[x]][1] != x;
}
int lct_dir(int x) {
    return lct_ch[lct_fa[x]][1] == x;
}
void lct_up(int x) {
    lct_xs[x] = lct_val[x] ^ lct_xs[lct_ch[x][0]] ^ lct_xs[lct_ch[x][1]];
}
void lct_apply_rev(int x) {
    if (x) swap(lct_ch[x][0], lct_ch[x][1]), lct_rev[x] ^= 1;
}
void lct_down(int x) {
    if (lct_rev[x])
        lct_apply_rev(lct_ch[x][0]), lct_apply_rev(lct_ch[x][1]), lct_rev[x] = 0;
}
void lct_rot(int x) {
    int y = lct_fa[x], z = lct_fa[y], k = lct_dir(x);
    if (!lct_isroot(y)) lct_ch[z][lct_dir(y)] = x;
    lct_fa[x] = z, lct_ch[y][k] = lct_ch[x][k ^ 1];
    if (lct_ch[x][k ^ 1]) lct_fa[lct_ch[x][k ^ 1]] = y;
    lct_ch[x][k ^ 1] = y, lct_fa[y] = x, lct_up(y), lct_up(x);
}
void lct_splay(int x) {
    static int st[LCT_N];
    int top = 0, u = x;
    for (st[top++] = u; !lct_isroot(u); u = lct_fa[u]) st[top++] = lct_fa[u];
    while (top) lct_down(st[--top]);
    while (!lct_isroot(x)) {
        int y = lct_fa[x];
        if (!lct_isroot(y)) lct_rot(lct_dir(x) == lct_dir(y) ? y : x);
        lct_rot(x);
    }
}
void lct_access(int x) {
    for (int y = 0; x; y = x, x = lct_fa[x]) lct_splay(x), lct_ch[x][1] = y, lct_up(x);
}
void lct_makeroot(int x) {
    lct_access(x), lct_splay(x), lct_apply_rev(x);
}
int lct_findroot(int x) {
    lct_access(x), lct_splay(x);
    while (lct_ch[x][0]) lct_down(x), x = lct_ch[x][0];
    return lct_splay(x), x;
}
void lct_split(int x, int y) {
    lct_makeroot(x), lct_access(y), lct_splay(y);
}
bool lct_link(int x, int y) {
    lct_makeroot(x);
    return lct_findroot(y) == x ? false : (lct_fa[x] = y, true);
}
bool lct_cut(int x, int y) {
    lct_makeroot(x);
    if (lct_findroot(y) != x || lct_fa[y] != x || lct_ch[y][0]) return false;
    return lct_fa[y] = lct_ch[x][1] = 0, lct_up(x), true;
}
void lct_set(int x, int v) {
    lct_splay(x), lct_val[x] = v, lct_up(x);
}
int lct_path_xor(int x, int y) {
    return lct_split(x, y), lct_xs[y];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
