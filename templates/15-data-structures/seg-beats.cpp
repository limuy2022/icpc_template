#include <bits/stdc++.h>
using namespace std;
namespace SB {
// 吉司机线段树：区间取 min、区间加、区间和与历史最大值，1-based
constexpr int SB_N = 100005;
constexpr long long SB_NEG = -(1LL << 60);
long long sum[SB_N << 2], mx[SB_N << 2], smx[SB_N << 2], hmx[SB_N << 2];
long long am[SB_N << 2], ao[SB_N << 2], ham[SB_N << 2], hao[SB_N << 2];
int cnt[SB_N << 2];
void up(int u) {
    int l = u << 1, r = l | 1;
    sum[u] = sum[l] + sum[r], hmx[u] = max(hmx[l], hmx[r]);
    if (mx[l] == mx[r])
        mx[u] = mx[l], cnt[u] = cnt[l] + cnt[r], smx[u] = max(smx[l], smx[r]);
    else {
        int a = mx[l] > mx[r] ? l : r, b = a ^ 1;
        mx[u] = mx[a], cnt[u] = cnt[a], smx[u] = max(smx[a], mx[b]);
    }
}
void app(int u, int len, long long dam, long long dao, long long dham, long long dhao) {
    sum[u] += dam * cnt[u] + dao * (len - cnt[u]);
    hmx[u] = max(hmx[u], mx[u] + dham);
    ham[u] = max(ham[u], am[u] + dham);
    hao[u] = max(hao[u], ao[u] + dhao);
    mx[u] += dam, am[u] += dam, ao[u] += dao;
    if (smx[u] != SB_NEG) smx[u] += dao;
}
void down(int u, int l, int r) {
    int mid = (l + r) >> 1, ls = u << 1, rs = ls | 1;
    long long mv = max(mx[ls], mx[rs]);
    // 只有含父区间最大值的孩子才接收最大值专用标记。
    for (int c : {ls, rs}) {
        int len = c == ls ? mid - l + 1 : r - mid;
        if (mx[c] == mv)
            app(c, len, am[u], ao[u], ham[u], hao[u]);
        else
            app(c, len, ao[u], ao[u], hao[u], hao[u]);
    }
    am[u] = ao[u] = ham[u] = hao[u] = 0;
}
void build(int u, int l, int r, const long long* a) {
    am[u] = ao[u] = ham[u] = hao[u] = 0;
    if (l == r) {
        sum[u] = mx[u] = hmx[u] = a[l], smx[u] = SB_NEG, cnt[u] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(u << 1, l, mid, a), build(u << 1 | 1, mid + 1, r, a), up(u);
}
void upd(int u, int l, int r, int ql, int qr, long long v, bool is_min) {
    if (ql > qr || qr < l || r < ql || (is_min && mx[u] <= v)) return;
    // 取 min 时，若 v 等于次大值，两组会合并，必须下探。
    if (ql <= l && r <= qr && (!is_min || smx[u] < v || l == r)) {
        long long d = is_min ? v - mx[u] : v, o = is_min ? 0 : v;
        return app(u, r - l + 1, d, o, d, o);
    }
    down(u, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) upd(u << 1, l, mid, ql, qr, v, is_min);
    if (qr > mid) upd(u << 1 | 1, mid + 1, r, ql, qr, v, is_min);
    up(u);
}
pair<long long, long long> query(int u, int l, int r, int ql,
                                 int qr) { // {sum, hmax}
    if (ql > qr || qr < l || r < ql) return {0, SB_NEG};
    if (ql <= l && r <= qr) return {sum[u], hmx[u]};
    down(u, l, r);
    int mid = (l + r) >> 1;
    pair<long long, long long> res = {0, SB_NEG};
    if (ql <= mid) {
        auto t = query(u << 1, l, mid, ql, qr);
        res.first += t.first, res.second = max(res.second, t.second);
    }
    if (qr > mid) {
        auto t = query(u << 1 | 1, mid + 1, r, ql, qr);
        res.first += t.first, res.second = max(res.second, t.second);
    }
    return res;
}
} // namespace SB
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
