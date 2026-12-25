#include <bits/stdc++.h>
using namespace std;
namespace HDSU {
// 可撤销并查集（按高度合并，不路径压缩，1-based）
constexpr int HDSU_N = 200005;
int fa[HDSU_N], h[HDSU_N], comps;
int st[HDSU_N], top;
void init(int n) {
    iota(fa + 1, fa + n + 1, 1);
    fill_n(h + 1, n, 0);
    comps = n, top = 0;
}
int find(int x) {
    // 只沿父链上跳；路径压缩会额外改父指针，栈里没有记录这些改动。
    while (fa[x] != x) x = fa[x];
    return x;
}
bool unite(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return false;
    if (h[x] < h[y]) swap(x, y);
    bool inc = h[x] == h[y];
    st[top++] = inc ? -y : y; // 负号表示父根高度加过 1
    fa[y] = x, h[x] += inc, --comps;
    return true;
}
void rollback(int snap) {
    while (top > snap && top > 0) {
        int t = st[--top], y = abs(t);
        // 等高合并才会增高，必须在断开父边前把父根高度减回去。
        if (t < 0) --h[fa[y]];
        fa[y] = y, ++comps;
    }
}
} // namespace HDSU
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
