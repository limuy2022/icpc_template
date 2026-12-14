#include <bits/stdc++.h>
using namespace std;
namespace LCT {
// Link Cut Tree（动态树：连边、删边、改点权、链上异或和，1-based）
constexpr int LCT_N = 200005;
int ch[LCT_N][2], fa[LCT_N], val[LCT_N], xs[LCT_N];
bool rev[LCT_N];
void init(int n) {
    for (int i = 1; i <= n; ++i)
        ch[i][0] = ch[i][1] = fa[i] = val[i] = xs[i] = 0, rev[i] = false;
}
// 辅助树根仍可能有路径父亲，要看父亲是否把它当作实儿子。
bool isroot(int x) {
    return ch[fa[x]][0] != x && ch[fa[x]][1] != x;
}
int dir(int x) {
    return ch[fa[x]][1] == x;
}
void up(int x) {
    xs[x] = val[x] ^ xs[ch[x][0]] ^ xs[ch[x][1]];
}
void apply_rev(int x) {
    if (x) swap(ch[x][0], ch[x][1]), rev[x] ^= 1;
}
void down(int x) {
    if (rev[x]) apply_rev(ch[x][0]), apply_rev(ch[x][1]), rev[x] = 0;
}
void rot(int x) {
    int y = fa[x], z = fa[y], k = dir(x);
    if (!isroot(y)) ch[z][dir(y)] = x;
    fa[x] = z, ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y, fa[y] = x, up(y), up(x);
}
void splay(int x) {
    static int st[LCT_N];
    int top = 0, u = x;
    for (st[top++] = u; !isroot(u); u = fa[u]) st[top++] = fa[u];
    while (top) down(st[--top]);
    while (!isroot(x)) {
        int y = fa[x];
        if (!isroot(y)) rot(dir(x) == dir(y) ? y : x);
        rot(x);
    }
}
void access(int x) {
    // 逐层把通往原 x 的路径接成右子树，原右子树转为虚子树。
    for (int y = 0; x; y = x, x = fa[x]) splay(x), ch[x][1] = y, up(x);
}
void makeroot(int x) {
    access(x), splay(x), apply_rev(x);
}
int findroot(int x) {
    access(x), splay(x);
    while (ch[x][0]) down(x), x = ch[x][0];
    return splay(x), x;
}
void split(int x, int y) {
    makeroot(x), access(y), splay(y);
}
bool link(int x, int y) {
    makeroot(x);
    return findroot(y) == x ? false : (fa[x] = y, true);
}
bool cut(int x, int y) {
    makeroot(x);
    if (findroot(y) != x || fa[y] != x || ch[y][0]) return false;
    return fa[y] = ch[x][1] = 0, up(x), true;
}
void set(int x, int v) {
    splay(x), val[x] = v, up(x);
}
int path_xor(int x, int y) {
    return split(x, y), xs[y];
}
} // namespace LCT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
