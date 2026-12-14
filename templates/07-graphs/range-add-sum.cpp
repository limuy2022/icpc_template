#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace SEG {
int n;
ll sum[4 * GN + 4]{}, lazy[4 * GN + 4]{};
void init(int n_) {
    n = n_;
    fill_n(sum, 4 * n + 4, 0);
    fill_n(lazy, 4 * n + 4, 0);
}
// 区间为 [l,r)，整段加 v 时区间和增加 (r-l)*v。
void apply(int o, int l, int r, ll v) {
    sum[o] += v * (r - l);
    lazy[o] += v;
}
void push(int o, int l, int r) {
    if (r - l <= 1 || lazy[o] == 0) return;
    int mid = (l + r) / 2;
    apply(o * 2, l, mid, lazy[o]);
    apply(o * 2 + 1, mid, r, lazy[o]);
    lazy[o] = 0;
}
void update(int o, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) {
        apply(o, l, r, v);
        return;
    }
    push(o, l, r);
    int mid = (l + r) / 2;
    if (ql < mid) update(o * 2, l, mid, ql, qr, v);
    if (qr > mid) update(o * 2 + 1, mid, r, ql, qr, v);
    sum[o] = sum[o * 2] + sum[o * 2 + 1];
}
ll query(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return sum[o];
    push(o, l, r);
    int mid = (l + r) / 2;
    ll ans = 0;
    if (ql < mid) ans += query(o * 2, l, mid, ql, qr);
    if (qr > mid) ans += query(o * 2 + 1, mid, r, ql, qr);
    return ans;
}
void add(int l, int r, ll v) {
    if (l < r) update(1, 1, n + 1, l, r, v);
}
ll get(int l, int r) {
    return l < r ? query(1, 1, n + 1, l, r) : 0;
}
} // namespace SEG
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
