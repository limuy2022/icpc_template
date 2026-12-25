#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../15-data-structures/dsu-rollback.cpp"
#endif // PDF: endhide
namespace SD {
// 线段树分治（时间轴 [1..T] 动态加删边维护连通块数，依赖 RDSU）
constexpr int SD_T = 100005;
int N, q, ans[SD_T];
vector<pair<int, int>> edges[SD_T << 2];
void init(int n, int T) {
    N = n, q = T;
    for (int i = 1; i <= 4 * T; ++i) edges[i].clear();
}
void add(int u, int l, int r, int ql, int qr, pair<int, int> e) {
    if (ql > qr || ql > r || qr < l) return;
    if (ql <= l && r <= qr) return edges[u].push_back(e);
    int mid = (l + r) >> 1;
    if (ql <= mid) add(u << 1, l, mid, ql, qr, e);
    if (qr > mid) add(u << 1 | 1, mid + 1, r, ql, qr, e);
}
void dfs(int u, int l, int r) {
    int snap = RDSU::top;
    // 根到叶的路径恰好收集该时刻有效的边，退出时恢复进入前的快照。
    for (auto [x, y] : edges[u]) RDSU::unite(x, y);
    if (l == r) {
        ans[l] = RDSU::comps;
    } else {
        int mid = (l + r) >> 1;
        dfs(u << 1, l, mid), dfs(u << 1 | 1, mid + 1, r);
    }
    RDSU::rollback(snap);
}
void solve() {
    RDSU::init(N);
    if (q > 0) dfs(1, 1, q);
}
} // namespace SD
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
