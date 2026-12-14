#include <bits/stdc++.h>
using namespace std;
namespace WDSU {
// 带权并查集（pot[x] - pot[root] = d[x]，1-based）
constexpr int WDSU_N = 200005;
int fa[WDSU_N];
long long d[WDSU_N];
void init(int n) {
    iota(fa + 1, fa + n + 1, 1);
    fill_n(d + 1, n, 0);
}
int find(int x) {
    if (fa[x] == x) return x;
    // 先递归更新父亲到根的势差，再把这段势差加到 x 上。
    int r = find(fa[x]);
    d[x] += d[fa[x]];
    return fa[x] = r;
}
bool unite(int x, int y, long long w) { // pot[x] - pot[y] == w
    int rx = find(x), ry = find(y);
    if (rx == ry) return d[x] - d[y] == w;
    // 由 w=d[x]+pot[rx]-pot[ry]-d[y] 解出两根间的势差。
    fa[rx] = ry, d[rx] = w + d[y] - d[x];
    return true;
}
} // namespace WDSU
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
