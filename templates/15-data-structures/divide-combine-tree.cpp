#include <bits/stdc++.h>
using namespace std;
namespace DCT {
// 析合树（排列连续段结构，O(n log n)，1-based 排列 p[1..n]）
constexpr int DCT_N = 100005;
int L[DCT_N * 2], R[DCT_N * 2], lo[DCT_N * 2], hi[DCT_N * 2];
int type[DCT_N * 2], tot, N, seg[DCT_N << 2], tag[DCT_N << 2];
vector<int> ch[DCT_N * 2];
void sadd(int u, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) return void((seg[u] += v, tag[u] += v));
    int mid = (l + r) >> 1;
    if (ql <= mid) sadd(u << 1, l, mid, ql, qr, v);
    if (qr > mid) sadd(u << 1 | 1, mid + 1, r, ql, qr, v);
    seg[u] = min(seg[u << 1], seg[u << 1 | 1]) + tag[u];
}
int zero(int u, int l, int r, int acc = 0) {
    if (seg[u] + acc > 0) return N + 1;
    if (l == r) return l;
    int mid = (l + r) >> 1;
    acc += tag[u];
    return seg[u << 1] + acc == 0 ? zero(u << 1, l, mid, acc)
                                  : zero(u << 1 | 1, mid + 1, r, acc);
}
int node(int l, int r, int mn, int mx, int tp) {
    int u = ++tot;
    L[u] = l, R[u] = r, lo[u] = mn, hi[u] = mx, type[u] = tp;
    return ch[u].clear(), u;
}
int build(const int* p, int n) {
    N = n, tot = 0;
    fill_n(seg, 4 * n + 5, 0), fill_n(tag, 4 * n + 5, 0);
    vector<int> smx = {0}, smn = {0}, st;
    // 对每个左端点 l 维护 max-min-(i-l)，排列中为 0 即连续段。
    for (int i = 1; i <= n; ++i) {
        auto pop_st = [&](vector<int>& s, bool is_mx) {
            while (s.size() > 1 && (is_mx ? p[s.back()] < p[i] : p[s.back()] > p[i])) {
                int r = s.back();
                s.pop_back();
                sadd(1, 1, n, s.back() + 1, r, is_mx ? p[i] - p[r] : p[r] - p[i]);
            }
            s.push_back(i);
        };
        pop_st(smx, true), pop_st(smn, false);
        // 右端点前进一步，所有旧区间的长度都增加 1。
        if (i > 1) sadd(1, 1, n, 1, i - 1, -1);
        int cur = node(i, i, p[i], p[i], 0);
        for (int lim = zero(1, 1, n); !st.empty() && L[st.back()] >= lim;) {
            int top = st.back();
            bool inc = hi[top] + 1 == lo[cur], dec = hi[cur] + 1 == lo[top];
            bool same = type[top] && ((lo[ch[top][0]] < lo[ch[top][1]]) ? inc : dec);
            if (same) {
                R[top] = R[cur], lo[top] = min(lo[top], lo[cur]);
                hi[top] = max(hi[top], hi[cur]);
                ch[top].push_back(cur), cur = top, st.pop_back();
            } else {
                int par = node(L[cur], R[cur], lo[cur], hi[cur], inc || dec);
                ch[par] = {cur};
                do {
                    int x = st.back();
                    st.pop_back(), L[par] = L[x];
                    lo[par] = min(lo[par], lo[x]);
                    hi[par] = max(hi[par], hi[x]), ch[par].push_back(x);
                } while (hi[par] - lo[par] != R[par] - L[par]);
                reverse(ch[par].begin(), ch[par].end()), cur = par;
            }
        }
        st.push_back(cur);
    }
    return st.empty() ? 0 : st.back();
}
long long count_segs() {
    long long ans = 0;
    for (int u = 1; u <= tot; ++u)
        ans += type[u] ? 1LL * (int)ch[u].size() * ((int)ch[u].size() - 1) / 2 : 1;
    return ans;
}
} // namespace DCT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
