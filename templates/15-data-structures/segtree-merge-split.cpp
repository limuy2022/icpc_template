#include <bits/stdc++.h>
using namespace std;
namespace SGT {
// 动态开点权值线段树合并与分裂（值域 [1, V]，单点加 / 合并 / 按前 k 小分裂 / 按值域分裂）
constexpr int SGT_M = 200005 * 22;
int ls[SGT_M], rs[SGT_M], tot;
long long sum[SGT_M];
void init() {
    tot = 0;
}
int node() {
    int u = ++tot;
    ls[u] = rs[u] = 0, sum[u] = 0;
    return u;
}
void add(int& u, int l, int r, int pos, long long v) {
    if (!u) u = node();
    sum[u] += v;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (pos <= mid)
        add(ls[u], l, mid, pos, v);
    else
        add(rs[u], mid + 1, r, pos, v);
}
int merge(int x, int y, int l, int r) { // 将 y 合并进 x，返回新根
    // 合并直接复用原节点，合并后不要再把两棵旧树当作独立版本。
    if (!x || !y) return x | y;
    if (l == r) return sum[x] += sum[y], x;
    int mid = (l + r) >> 1;
    ls[x] = merge(ls[x], ls[y], l, mid);
    rs[x] = merge(rs[x], rs[y], mid + 1, r);
    sum[x] = sum[ls[x]] + sum[rs[x]];
    return x;
}
// 按前 k 小分裂：x 保留前 k 个，其余分给 y（0 <= k <= sum[x]）
void split_kth(int& x, int& y, long long k) {
    if (!x || k <= 0) return y = x, x = 0, void();
    if (k >= sum[x]) return void(y = 0);
    y = node();
    long long lcnt = sum[ls[x]];
    if (k > lcnt)
        split_kth(rs[x], rs[y], k - lcnt);
    else
        swap(rs[x], rs[y]);
    if (k < lcnt) split_kth(ls[x], ls[y], k);
    sum[y] = sum[x] - k, sum[x] = k;
}
// 按值域 [ql, qr] 分裂：将 x 中值域在 [ql, qr] 的部分拆到 y 中
void split_range(int& x, int& y, int l, int r, int ql, int qr) {
    if (!x || qr < l || r < ql) return void(y = 0);
    if (ql <= l && r <= qr) return y = x, x = 0, void();
    y = node();
    int mid = (l + r) >> 1;
    if (ql <= mid) split_range(ls[x], ls[y], l, mid, ql, qr);
    if (qr > mid) split_range(rs[x], rs[y], mid + 1, r, ql, qr);
    sum[x] = sum[ls[x]] + sum[rs[x]];
    sum[y] = sum[ls[y]] + sum[rs[y]];
}
int kth(int u, int l, int r, long long k) { // 查第 k 小值（1-based）
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (k <= sum[ls[u]]) return kth(ls[u], l, mid, k);
    return kth(rs[u], mid + 1, r, k - sum[ls[u]]);
}
} // namespace SGT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
