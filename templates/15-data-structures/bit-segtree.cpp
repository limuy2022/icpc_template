#include <bits/stdc++.h>
using namespace std;
// 树状数组套动态开点权值线段树（带修区间第 k 小，1-based）
constexpr int BS_N = 100005, BS_M = 4000005;
int bs_n, bs_V, bs_tot, bs_rt[BS_N], bs_ls[BS_M], bs_rs[BS_M], bs_cnt[BS_M];
void bs_init(int n, int V) {
    bs_n = n, bs_V = V, bs_tot = 0;
    fill_n(bs_rt + 1, n, 0);
}
void bs_seg_add(int& u, int l, int r, int pos, int d) {
    if (!u) u = ++bs_tot, bs_ls[u] = bs_rs[u] = bs_cnt[u] = 0;
    bs_cnt[u] += d;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (pos <= mid)
        bs_seg_add(bs_ls[u], l, mid, pos, d);
    else
        bs_seg_add(bs_rs[u], mid + 1, r, pos, d);
}
void bs_add(int idx, int val, int d) {
    for (; idx <= bs_n; idx += idx & -idx) bs_seg_add(bs_rt[idx], 1, bs_V, val, d);
}
int bs_kth(int ql, int qr, int k) { // 闭区间 [ql, qr] 第 k 小
    int add_u[25], sub_u[25], na = 0, ns = 0;
    for (int i = qr; i > 0; i -= i & -i) add_u[na++] = bs_rt[i];
    for (int i = ql - 1; i > 0; i -= i & -i) sub_u[ns++] = bs_rt[i];
    int l = 1, r = bs_V;
    while (l < r) {
        int mid = (l + r) >> 1, lc = 0;
        for (int i = 0; i < na; ++i) lc += bs_cnt[bs_ls[add_u[i]]];
        for (int i = 0; i < ns; ++i) lc -= bs_cnt[bs_ls[sub_u[i]]];
        if (k <= lc) {
            for (int i = 0; i < na; ++i) add_u[i] = bs_ls[add_u[i]];
            for (int i = 0; i < ns; ++i) sub_u[i] = bs_ls[sub_u[i]];
            r = mid;
        } else {
            k -= lc;
            for (int i = 0; i < na; ++i) add_u[i] = bs_rs[add_u[i]];
            for (int i = 0; i < ns; ++i) sub_u[i] = bs_rs[sub_u[i]];
            l = mid + 1;
        }
    }
    return l;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
