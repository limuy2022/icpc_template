#include <bits/stdc++.h>
using namespace std;
namespace RDSU {
// 可撤销并查集（按大小合并，不路径压缩，1-based）
constexpr int RDSU_N = 200005;
int fa[RDSU_N], sz[RDSU_N], comps;
int st[RDSU_N], top;
void init(int n) {
    iota(fa + 1, fa + n + 1, 1);
    fill_n(sz + 1, n, 1);
    comps = n, top = 0;
}
int find(int x) {
    while (fa[x] != x) x = fa[x];
    return x;
}
bool unite(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return false;
    // 非根的大小不再更新，按后进先出撤销时只需记住子根。
    if (sz[x] < sz[y]) swap(x, y);
    st[top++] = y;
    fa[y] = x, sz[x] += sz[y], --comps;
    return true;
}
void rollback(int snap) {
    // 每次只撤销成功的合并；先恢复父根大小，再断开父边。
    while (top > snap && top > 0) {
        int y = st[--top];
        sz[fa[y]] -= sz[y], fa[y] = y, ++comps;
    }
}
} // namespace RDSU
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
