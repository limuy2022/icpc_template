#include <bits/stdc++.h>
using namespace std;
namespace PST {
constexpr int PST_N = 100005, PST_M = PST_N * 22;
int ls[PST_M], rs[PST_M], cnt[PST_M], rt[PST_N], tot;
void init() {
    tot = 0;
    rt[0] = 0;
}
int update(int pre, int l, int r, int pos) {
    // 沿更新路径复制节点，未修改的一侧沿用旧版本的儿子。
    int u = ++tot;
    ls[u] = ls[pre], rs[u] = rs[pre], cnt[u] = cnt[pre] + 1;
    if (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid)
            ls[u] = update(ls[pre], l, mid, pos);
        else
            rs[u] = update(rs[pre], mid + 1, r, pos);
    }
    return u;
}
// 查询版本区间 (u, v] 内第 k 小（1-based）；离散化值域 [1, M]
int kth(int u, int v, int l, int r, int k) {
    if (l == r) return l;
    // 左子树计数之差就是区间内落在左半值域的元素数。
    int mid = (l + r) >> 1, left_cnt = cnt[ls[v]] - cnt[ls[u]];
    if (k <= left_cnt) return kth(ls[u], ls[v], l, mid, k);
    return kth(rs[u], rs[v], mid + 1, r, k - left_cnt);
}
} // namespace PST
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
