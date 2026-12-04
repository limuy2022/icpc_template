#include <bits/stdc++.h>
using namespace std;
// 吉司机线段树：区间取 min、区间加、区间和与历史最大值，1-based
constexpr int SB_N = 100005;
constexpr long long SB_NEG = -(1LL << 60);
long long sb_sum[SB_N << 2], sb_mx[SB_N << 2], sb_smx[SB_N << 2], sb_hmx[SB_N << 2];
long long sb_am[SB_N << 2], sb_ao[SB_N << 2], sb_ham[SB_N << 2], sb_hao[SB_N << 2];
int sb_cnt[SB_N << 2];
void sb_up(int u) {
    int l = u << 1, r = l | 1;
    sb_sum[u] = sb_sum[l] + sb_sum[r], sb_hmx[u] = max(sb_hmx[l], sb_hmx[r]);
    if (sb_mx[l] == sb_mx[r])
        sb_mx[u] = sb_mx[l], sb_cnt[u] = sb_cnt[l] + sb_cnt[r],
        sb_smx[u] = max(sb_smx[l], sb_smx[r]);
    else {
        int a = sb_mx[l] > sb_mx[r] ? l : r, b = a ^ 1;
        sb_mx[u] = sb_mx[a], sb_cnt[u] = sb_cnt[a],
        sb_smx[u] = max(sb_smx[a], sb_mx[b]);
    }
}
void sb_app(int u, int len, long long am, long long ao, long long ham, long long hao) {
    sb_sum[u] += am * sb_cnt[u] + ao * (len - sb_cnt[u]);
    sb_hmx[u] = max(sb_hmx[u], sb_mx[u] + ham);
    sb_ham[u] = max(sb_ham[u], sb_am[u] + ham);
    sb_hao[u] = max(sb_hao[u], sb_ao[u] + hao);
    sb_mx[u] += am, sb_am[u] += am, sb_ao[u] += ao;
    if (sb_smx[u] != SB_NEG) sb_smx[u] += ao;
}
void sb_down(int u, int l, int r) {
    int mid = (l + r) >> 1, ls = u << 1, rs = ls | 1;
    long long mv = max(sb_mx[ls], sb_mx[rs]);
    for (int c : {ls, rs}) {
        int len = c == ls ? mid - l + 1 : r - mid;
        if (sb_mx[c] == mv)
            sb_app(c, len, sb_am[u], sb_ao[u], sb_ham[u], sb_hao[u]);
        else
            sb_app(c, len, sb_ao[u], sb_ao[u], sb_hao[u], sb_hao[u]);
    }
    sb_am[u] = sb_ao[u] = sb_ham[u] = sb_hao[u] = 0;
}
void sb_build(int u, int l, int r, const long long* a) {
    sb_am[u] = sb_ao[u] = sb_ham[u] = sb_hao[u] = 0;
    if (l == r) {
        sb_sum[u] = sb_mx[u] = sb_hmx[u] = a[l], sb_smx[u] = SB_NEG, sb_cnt[u] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    sb_build(u << 1, l, mid, a), sb_build(u << 1 | 1, mid + 1, r, a), sb_up(u);
}
void sb_upd(int u, int l, int r, int ql, int qr, long long v, bool is_min) {
    if (is_min && sb_mx[u] <= v) return;
    if (ql <= l && r <= qr && (!is_min || sb_smx[u] < v)) {
        long long d = is_min ? v - sb_mx[u] : v, o = is_min ? 0 : v;
        return sb_app(u, r - l + 1, d, o, d, o);
    }
    sb_down(u, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) sb_upd(u << 1, l, mid, ql, qr, v, is_min);
    if (qr > mid) sb_upd(u << 1 | 1, mid + 1, r, ql, qr, v, is_min);
    sb_up(u);
}
pair<long long, long long> sb_query(int u, int l, int r, int ql,
                                    int qr) { // {sum, hmax}
    if (ql <= l && r <= qr) return {sb_sum[u], sb_hmx[u]};
    sb_down(u, l, r);
    int mid = (l + r) >> 1;
    pair<long long, long long> res = {0, SB_NEG};
    if (ql <= mid) {
        auto t = sb_query(u << 1, l, mid, ql, qr);
        res.first += t.first, res.second = max(res.second, t.second);
    }
    if (qr > mid) {
        auto t = sb_query(u << 1 | 1, mid + 1, r, ql, qr);
        res.first += t.first, res.second = max(res.second, t.second);
    }
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
