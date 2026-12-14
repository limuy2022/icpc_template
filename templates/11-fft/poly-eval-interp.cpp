#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "fft.cpp"
#include "ntt.cpp"
#include "mtt-poly-inv.cpp"
#include "poly-div-ln.cpp"
#endif // PDF: endhide
// 多项式多点求值与快速插值（O(n log^2 n)）
vector<int> poly_multipoint_eval(const vector<int>& f, const vector<int>& xs) {
    int m = (int)xs.size();
    if (m == 0) return {};
    vector<vector<int>> tr(4 * m);
    function<void(int, int, int)> build = [&](int u, int l, int r) {
        if (l == r) {
            tr[u] = {(NTT_MOD - xs[l]) % NTT_MOD, 1};
            return;
        }
        int mid = (l + r) >> 1;
        build(u << 1, l, mid), build(u << 1 | 1, mid + 1, r);
        tr[u] = convolution_ntt(tr[u << 1], tr[u << 1 | 1]);
    };
    build(1, 0, m - 1);
    vector<int> res(m);
    function<void(int, int, int, vector<int>)> solve = [&](int u, int l, int r,
                                                           vector<int> cur) {
        cur = poly_div_mod(cur, tr[u]).second;
        // 对子树的乘积多项式取余，到叶子时模 (x-xi) 就是 f(xi)。
        if (l == r) {
            res[l] = cur.empty() ? 0 : cur[0];
            return;
        }
        int mid = (l + r) >> 1;
        solve(u << 1, l, mid, cur), solve(u << 1 | 1, mid + 1, r, cur);
    };
    solve(1, 0, m - 1, f);
    return res;
}
vector<int> poly_fast_interp(const vector<int>& xs, const vector<int>& ys) {
    int m = (int)xs.size();
    if (m == 0) return {};
    vector<vector<int>> tr(4 * m);
    function<void(int, int, int)> build = [&](int u, int l, int r) {
        if (l == r) {
            tr[u] = {(NTT_MOD - xs[l]) % NTT_MOD, 1};
            return;
        }
        int mid = (l + r) >> 1;
        build(u << 1, l, mid), build(u << 1 | 1, mid + 1, r);
        tr[u] = convolution_ntt(tr[u << 1], tr[u << 1 | 1]);
    };
    build(1, 0, m - 1);
    auto dv = poly_multipoint_eval(poly_deriv(tr[1]), xs);
    function<vector<int>(int, int, int)> calc = [&](int u, int l,
                                                    int r) -> vector<int> {
        // 插值点必须模意义下互异，否则乘积多项式在该点的导数为零。
        if (l == r) return {(int)(1LL * ys[l] * ntt_pow(dv[l], NTT_MOD - 2) % NTT_MOD)};
        int mid = (l + r) >> 1;
        auto L = convolution_ntt(calc(u << 1, l, mid), tr[u << 1 | 1]);
        auto R = convolution_ntt(calc(u << 1 | 1, mid + 1, r), tr[u << 1]);
        vector<int> res(max(L.size(), R.size()));
        for (int i = 0; i < (int)res.size(); ++i) {
            int a = i < (int)L.size() ? L[i] : 0, b = i < (int)R.size() ? R[i] : 0;
            res[i] = a + b >= NTT_MOD ? a + b - NTT_MOD : a + b;
        }
        return res;
    };
    return calc(1, 0, m - 1);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
