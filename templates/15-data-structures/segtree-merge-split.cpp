#include <bits/stdc++.h>
using namespace std;
// 动态开点权值线段树合并与分裂（值域 [1, V]，单点加 / 合并 / 按前 k 小分裂 / 按值域分裂）
constexpr int SGT_M = 200005 * 22;
int sgt_ls[SGT_M], sgt_rs[SGT_M], sgt_tot;
long long sgt_sum[SGT_M];
void sgt_init() {
    sgt_tot = 0;
}
int sgt_new() {
    int u = ++sgt_tot;
    sgt_ls[u] = sgt_rs[u] = 0, sgt_sum[u] = 0;
    return u;
}
void sgt_add(int& u, int l, int r, int pos, long long v) {
    if (!u) u = sgt_new();
    sgt_sum[u] += v;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (pos <= mid)
        sgt_add(sgt_ls[u], l, mid, pos, v);
    else
        sgt_add(sgt_rs[u], mid + 1, r, pos, v);
}
int sgt_merge(int x, int y, int l, int r) { // 将 y 合并进 x，返回新根
    if (!x || !y) return x | y;
    if (l == r) return sgt_sum[x] += sgt_sum[y], x;
    int mid = (l + r) >> 1;
    sgt_ls[x] = sgt_merge(sgt_ls[x], sgt_ls[y], l, mid);
    sgt_rs[x] = sgt_merge(sgt_rs[x], sgt_rs[y], mid + 1, r);
    sgt_sum[x] = sgt_sum[sgt_ls[x]] + sgt_sum[sgt_rs[x]];
    return x;
}
// 按前 k 小分裂：x 保留前 k 个，其余分给 y（0 <= k <= sgt_sum[x]）
void sgt_split_kth(int& x, int& y, long long k) {
    if (!x || k <= 0) return y = x, x = 0, void();
    if (k >= sgt_sum[x]) return void(y = 0);
    y = sgt_new();
    long long lcnt = sgt_sum[sgt_ls[x]];
    if (k > lcnt)
        sgt_split_kth(sgt_rs[x], sgt_rs[y], k - lcnt);
    else
        swap(sgt_rs[x], sgt_rs[y]);
    if (k < lcnt) sgt_split_kth(sgt_ls[x], sgt_ls[y], k);
    sgt_sum[y] = sgt_sum[x] - k, sgt_sum[x] = k;
}
// 按值域 [ql, qr] 分裂：将 x 中值域在 [ql, qr] 的部分拆到 y 中
void sgt_split_range(int& x, int& y, int l, int r, int ql, int qr) {
    if (!x || qr < l || r < ql) return void(y = 0);
    if (ql <= l && r <= qr) return y = x, x = 0, void();
    y = sgt_new();
    int mid = (l + r) >> 1;
    if (ql <= mid) sgt_split_range(sgt_ls[x], sgt_ls[y], l, mid, ql, qr);
    if (qr > mid) sgt_split_range(sgt_rs[x], sgt_rs[y], mid + 1, r, ql, qr);
    sgt_sum[x] = sgt_sum[sgt_ls[x]] + sgt_sum[sgt_rs[x]];
    sgt_sum[y] = sgt_sum[sgt_ls[y]] + sgt_sum[sgt_rs[y]];
}
int sgt_kth(int u, int l, int r, long long k) { // 查第 k 小值（1-based）
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (k <= sgt_sum[sgt_ls[u]]) return sgt_kth(sgt_ls[u], l, mid, k);
    return sgt_kth(sgt_rs[u], mid + 1, r, k - sgt_sum[sgt_ls[u]]);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
