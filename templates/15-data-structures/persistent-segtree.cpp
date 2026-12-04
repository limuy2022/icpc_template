#include <bits/stdc++.h>
using namespace std;
constexpr int PST_N = 100005, PST_M = PST_N * 22;
int pst_ls[PST_M], pst_rs[PST_M], pst_cnt[PST_M], pst_rt[PST_N], pst_tot;
void pst_init() {
    pst_tot = 0;
    pst_rt[0] = 0;
}
int pst_update(int pre, int l, int r, int pos) {
    int u = ++pst_tot;
    pst_ls[u] = pst_ls[pre], pst_rs[u] = pst_rs[pre], pst_cnt[u] = pst_cnt[pre] + 1;
    if (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid)
            pst_ls[u] = pst_update(pst_ls[pre], l, mid, pos);
        else
            pst_rs[u] = pst_update(pst_rs[pre], mid + 1, r, pos);
    }
    return u;
}
// 查询版本区间 (u, v] 内第 k 小（1-based）；离散化值域 [1, M]
int pst_kth(int u, int v, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1, left_cnt = pst_cnt[pst_ls[v]] - pst_cnt[pst_ls[u]];
    if (k <= left_cnt) return pst_kth(pst_ls[u], pst_ls[v], l, mid, k);
    return pst_kth(pst_rs[u], pst_rs[v], mid + 1, r, k - left_cnt);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
