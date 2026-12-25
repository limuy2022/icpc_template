#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "fft.cpp"
#include "ntt.cpp"
#include "mtt-poly-inv.cpp"
#include "poly-div-ln.cpp"
#endif // PDF: endhide
// 多项式指数 exp(a) mod x^m，要求 a[0] == 0
vector<int> poly_exp(const vector<int>& a, int m) {
    if (m <= 0) return {};
    vector<int> b = {1};
    for (int len = 1; len < m; len <<= 1) {
        int lim = min(m, len << 1);
        auto lnb = poly_ln(b, lim);
        vector<int> d(lim);
        for (int i = 0; i < lim; ++i) {
            int ai = i < (int)a.size() ? a[i] : 0;
            d[i] = (ai - lnb[i] + NTT_MOD) % NTT_MOD;
        }
        d[0] = (d[0] + 1) % NTT_MOD;
        b = convolution_ntt(b, d);
        b.resize(lim);
    }
    b.resize(m);
    return b;
}
// 多项式开根 sqrt(a) mod x^m，要求 a[0] == 1
vector<int> poly_sqrt(const vector<int>& a, int m) {
    if (m <= 0) return {};
    vector<int> b = {1};
    const int inv2 = (NTT_MOD + 1) / 2;
    for (int len = 1; len < m; len <<= 1) {
        int lim = min(m, len << 1);
        vector<int> f(a.begin(), a.begin() + min((int)a.size(), lim));
        auto q = convolution_ntt(f, poly_inv(b, lim));
        b.resize(lim);
        for (int i = 0; i < lim; ++i) {
            int qi = i < (int)q.size() ? q[i] : 0;
            b[i] = (int)(1LL * (b[i] + qi) * inv2 % NTT_MOD);
        }
    }
    b.resize(m);
    return b;
}
// 多项式快速幂 a^k mod x^m（支持前导零与 a[0] != 1）
vector<int> poly_pow(const vector<int>& a, long long k, int m) {
    if (m <= 0) return {};
    vector<int> res(m, 0);
    if (k == 0) {
        if (m > 0) res[0] = 1;
        return res;
    }
    int z = 0;
    // 先剥离前导零项，取 k 次幂后最低次数也乘 k。
    while (z < (int)a.size() && a[z] == 0) ++z;
    if (z == (int)a.size() || (z > 0 && k >= (m + z - 1) / z)) return res;
    int sh = (int)(z * k), rem = m - sh, c = a[z];
    int ic = ntt_pow(c, NTT_MOD - 2);
    vector<int> f(min((int)a.size() - z, rem));
    for (int i = 0; i < (int)f.size(); ++i) f[i] = (int)(1LL * a[i + z] * ic % NTT_MOD);
    auto lf = poly_ln(f, rem);
    int km = (int)(k % NTT_MOD);
    for (int& x : lf) x = (int)(1LL * x * km % NTT_MOD);
    auto g = poly_exp(lf, rem);
    int ck = ntt_pow(c, k % (NTT_MOD - 1));
    for (int i = 0; i < rem; ++i) res[i + sh] = (int)(1LL * g[i] * ck % NTT_MOD);
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
