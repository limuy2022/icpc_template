#include <bits/stdc++.h>
using namespace std;
namespace LC {
constexpr int LC_N = 100005;
struct Line {
    long long k, b;
    long long eval(long long x) const { return k * x + b; }
} tr[LC_N * 4];
bool has[LC_N * 4];
int N;
void init(int n) { // 维护 [1,n] 最大值（求最小改 > 为 <、初值 LLONG_MAX、max 改 min）
    N = n;
    fill_n(has, 4 * n, false);
}
void insert(int o, int l, int r, int ql, int qr, Line nw) {
    if (ql > qr || qr < l || r < ql) return;
    int mid = (l + r) >> 1;
    if (ql <= l && r <= qr) {
        if (!has[o]) {
            tr[o] = nw, has[o] = true;
            return;
        }
        // 中点占优的线留在本层，另一条线至多还能在一侧胜出。
        if (nw.eval(mid) > tr[o].eval(mid)) swap(nw, tr[o]);
        if (l == r) return;
        if (nw.eval(l) > tr[o].eval(l)) insert(o << 1, l, mid, ql, qr, nw);
        if (nw.eval(r) > tr[o].eval(r)) insert(o << 1 | 1, mid + 1, r, ql, qr, nw);
        return;
    }
    if (ql <= mid) insert(o << 1, l, mid, ql, qr, nw);
    if (qr > mid) insert(o << 1 | 1, mid + 1, r, ql, qr, nw);
}
long long query(int o, int l, int r, int x) {
    long long res = has[o] ? tr[o].eval(x) : LLONG_MIN;
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) return max(res, query(o << 1, l, mid, x));
    return max(res, query(o << 1 | 1, mid + 1, r, x));
}
} // namespace LC
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
