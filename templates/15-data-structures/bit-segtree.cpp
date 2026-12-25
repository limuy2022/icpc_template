#include <bits/stdc++.h>
using namespace std;
namespace BS {
// 树状数组套动态开点权值线段树（带修区间第 k 小，1-based）
constexpr int BS_N = 50005, BS_M = 16000005;
int N, maxv, tot, rt[BS_N], ls[BS_M], rs[BS_M], cnt[BS_M];
void init(int n, int V) {
    N = n, maxv = V, tot = 0;
    fill_n(rt + 1, n, 0);
}
void seg_add(int& u, int l, int r, int pos, int d) {
    if (!u) u = ++tot, ls[u] = rs[u] = cnt[u] = 0;
    cnt[u] += d;
    if (l == r) return;
    int mid = l + ((r - l) >> 1);
    if (pos <= mid)
        seg_add(ls[u], l, mid, pos, d);
    else
        seg_add(rs[u], mid + 1, r, pos, d);
}
void add(int idx, int val, int d) {
    for (; idx <= N; idx += idx & -idx) seg_add(rt[idx], 1, maxv, val, d);
}
int kth(int ql, int qr, int k) { // [ql, qr] 第 k 小，要求 1<=k<=个数
    int add_u[25], sub_u[25], na = 0, ns = 0;
    // 收集右前缀与左前缀的根，逐层相减得到区间内落在左半的数量。
    for (int i = qr; i > 0; i -= i & -i) add_u[na++] = rt[i];
    for (int i = ql - 1; i > 0; i -= i & -i) sub_u[ns++] = rt[i];
    int l = 1, r = maxv;
    while (l < r) {
        int mid = l + ((r - l) >> 1), lc = 0;
        for (int i = 0; i < na; ++i) lc += cnt[ls[add_u[i]]];
        for (int i = 0; i < ns; ++i) lc -= cnt[ls[sub_u[i]]];
        if (k <= lc) {
            for (int i = 0; i < na; ++i) add_u[i] = ls[add_u[i]];
            for (int i = 0; i < ns; ++i) sub_u[i] = ls[sub_u[i]];
            r = mid;
        } else {
            k -= lc;
            for (int i = 0; i < na; ++i) add_u[i] = rs[add_u[i]];
            for (int i = 0; i < ns; ++i) sub_u[i] = rs[sub_u[i]];
            l = mid + 1;
        }
    }
    return l;
}
} // namespace BS
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
