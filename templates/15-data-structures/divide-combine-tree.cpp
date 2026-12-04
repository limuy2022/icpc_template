#include <bits/stdc++.h>
using namespace std;
// 析合树（排列连续段结构，O(n log n)，1-based 排列 p[1..n]）
constexpr int DCT_N = 100005;
int dct_l[DCT_N * 2], dct_r[DCT_N * 2], dct_mn[DCT_N * 2], dct_mx[DCT_N * 2];
int dct_tp[DCT_N * 2], dct_tot, dct_n, dct_seg[DCT_N << 2], dct_tag[DCT_N << 2];
vector<int> dct_ch[DCT_N * 2];
void dct_sadd(int u, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) return void((dct_seg[u] += v, dct_tag[u] += v));
    int mid = (l + r) >> 1;
    if (ql <= mid) dct_sadd(u << 1, l, mid, ql, qr, v);
    if (qr > mid) dct_sadd(u << 1 | 1, mid + 1, r, ql, qr, v);
    dct_seg[u] = min(dct_seg[u << 1], dct_seg[u << 1 | 1]) + dct_tag[u];
}
int dct_zero(int u, int l, int r, int acc = 0) {
    if (dct_seg[u] + acc > 0) return dct_n + 1;
    if (l == r) return l;
    int mid = (l + r) >> 1;
    acc += dct_tag[u];
    return dct_seg[u << 1] + acc == 0 ? dct_zero(u << 1, l, mid, acc)
                                      : dct_zero(u << 1 | 1, mid + 1, r, acc);
}
int dct_node(int l, int r, int mn, int mx, int tp) {
    int u = ++dct_tot;
    dct_l[u] = l, dct_r[u] = r, dct_mn[u] = mn, dct_mx[u] = mx, dct_tp[u] = tp;
    return dct_ch[u].clear(), u;
}
int dct_build(const int* p, int n) {
    dct_n = n, dct_tot = 0;
    fill_n(dct_seg, 4 * n + 5, 0), fill_n(dct_tag, 4 * n + 5, 0);
    vector<int> smx = {0}, smn = {0}, st;
    for (int i = 1; i <= n; ++i) {
        auto pop_st = [&](vector<int>& s, bool is_mx) {
            while (s.size() > 1 && (is_mx ? p[s.back()] < p[i] : p[s.back()] > p[i])) {
                int r = s.back();
                s.pop_back();
                dct_sadd(1, 1, n, s.back() + 1, r, is_mx ? p[i] - p[r] : p[r] - p[i]);
            }
            s.push_back(i);
        };
        pop_st(smx, true), pop_st(smn, false);
        if (i > 1) dct_sadd(1, 1, n, 1, i - 1, -1);
        int cur = dct_node(i, i, p[i], p[i], 0);
        for (int lim = dct_zero(1, 1, n); !st.empty() && dct_l[st.back()] >= lim;) {
            int top = st.back();
            bool inc = dct_mx[top] + 1 == dct_mn[cur],
                 dec = dct_mx[cur] + 1 == dct_mn[top];
            bool same = dct_tp[top] &&
                        ((dct_mn[dct_ch[top][0]] < dct_mn[dct_ch[top][1]]) ? inc : dec);
            if (same) {
                dct_r[top] = dct_r[cur], dct_mn[top] = min(dct_mn[top], dct_mn[cur]);
                dct_mx[top] = max(dct_mx[top], dct_mx[cur]);
                dct_ch[top].push_back(cur), cur = top, st.pop_back();
            } else {
                int par = dct_node(dct_l[cur], dct_r[cur], dct_mn[cur], dct_mx[cur],
                                   inc || dec);
                dct_ch[par] = {cur};
                do {
                    int x = st.back();
                    st.pop_back(), dct_l[par] = dct_l[x];
                    dct_mn[par] = min(dct_mn[par], dct_mn[x]);
                    dct_mx[par] = max(dct_mx[par], dct_mx[x]), dct_ch[par].push_back(x);
                } while (dct_mx[par] - dct_mn[par] != dct_r[par] - dct_l[par]);
                reverse(dct_ch[par].begin(), dct_ch[par].end()), cur = par;
            }
        }
        st.push_back(cur);
    }
    return st.empty() ? 0 : st.back();
}
long long dct_count_segs() {
    long long ans = 0;
    for (int u = 1; u <= dct_tot; ++u)
        ans += dct_tp[u] ? 1LL * (int)dct_ch[u].size() * ((int)dct_ch[u].size() - 1) / 2
                         : 1;
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
