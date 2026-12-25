#include <bits/stdc++.h>
using namespace std;
namespace LT {
// 左偏树（小根可并堆，1-based）
constexpr int LT_N = 200005;
long long val[LT_N];
int ls[LT_N], rs[LT_N], dist[LT_N], fa[LT_N];
bool del[LT_N];
void init(int n, const long long* a) {
    fa[0] = 0;
    for (int i = 1; i <= n; ++i) {
        val[i] = a[i], fa[i] = i;
        ls[i] = rs[i] = dist[i] = 0, del[i] = false;
    }
}
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
int merge(int x, int y) {
    if (!x || !y) return x | y;
    if (x == y) return x;
    if (val[x] > val[y] || (val[x] == val[y] && x > y)) swap(x, y);
    rs[x] = merge(rs[x], y);
    // 短路径长度较小的儿子放右边，合并只沿右链递归。
    if (dist[ls[x]] < dist[rs[x]]) swap(ls[x], rs[x]);
    dist[x] = dist[rs[x]] + 1;
    if (ls[x]) fa[ls[x]] = x;
    if (rs[x]) fa[rs[x]] = x;
    return fa[x] = x;
}
void unite(int x, int y) {
    if (del[x] || del[y]) return;
    x = find(x), y = find(y);
    if (x != y) merge(x, y);
}
pair<long long, int> pop(int x) {
    if (del[x]) return {0, -1};
    x = find(x), del[x] = true;
    int nr = merge(ls[x], rs[x]);
    if (ls[x]) fa[ls[x]] = nr;
    if (rs[x]) fa[rs[x]] = nr;
    fa[x] = nr;
    ls[x] = rs[x] = dist[x] = 0;
    return {val[x], x};
}
} // namespace LT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
