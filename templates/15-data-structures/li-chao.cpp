#include <bits/stdc++.h>
using namespace std;
constexpr int LC_N = 100005;
struct Line {
    long long k, b;
    long long eval(long long x) const { return k * x + b; }
} lc_tr[LC_N * 4];
bool lc_has[LC_N * 4];
int lc_n;
void lc_init(int n) { // 维护 x in [1, n] 的最大值（求最小值把 > 改 <）
    lc_n = n;
    fill_n(lc_has + 1, 4 * n, false);
}
void lc_insert(int o, int l, int r, int ql, int qr, Line nw) {
    int mid = (l + r) >> 1;
    if (ql <= l && r <= qr) {
        if (!lc_has[o]) {
            lc_tr[o] = nw, lc_has[o] = true;
            return;
        }
        if (nw.eval(mid) > lc_tr[o].eval(mid)) swap(nw, lc_tr[o]);
        if (l == r) return;
        if (nw.eval(l) > lc_tr[o].eval(l)) lc_insert(o << 1, l, mid, ql, qr, nw);
        if (nw.eval(r) > lc_tr[o].eval(r))
            lc_insert(o << 1 | 1, mid + 1, r, ql, qr, nw);
        return;
    }
    if (ql <= mid) lc_insert(o << 1, l, mid, ql, qr, nw);
    if (qr > mid) lc_insert(o << 1 | 1, mid + 1, r, ql, qr, nw);
}
long long lc_query(int o, int l, int r, int x) {
    long long res = lc_has[o] ? lc_tr[o].eval(x) : LLONG_MIN;
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) return max(res, lc_query(o << 1, l, mid, x));
    return max(res, lc_query(o << 1 | 1, mid + 1, r, x));
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
