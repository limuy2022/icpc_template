#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "fft.cpp"
#include "ntt.cpp"
#include "mtt-poly-inv.cpp"
#endif // PDF: endhide
// 多项式求导、积分、带余除法与对数（模 NTT_MOD）
vector<int> poly_deriv(const vector<int>& a) {
    if (a.size() <= 1) return {0};
    vector<int> r(a.size() - 1);
    for (int i = 1; i < (int)a.size(); ++i) r[i - 1] = (int)(1LL * a[i] * i % NTT_MOD);
    return r;
}
vector<int> poly_integ(const vector<int>& a) {
    vector<int> r(a.size() + 1);
    for (int i = 0; i < (int)a.size(); ++i)
        r[i + 1] = (int)(1LL * a[i] * ntt_pow(i + 1, NTT_MOD - 2) % NTT_MOD);
    return r;
}
pair<vector<int>, vector<int>> poly_div_mod(vector<int> a, vector<int> b) {
    while (b.size() > 1 && b.back() == 0) b.pop_back();
    while (a.size() > 1 && a.back() == 0) a.pop_back();
    int n = (int)a.size(), m = (int)b.size();
    if (n < m) return {{0}, a};
    // 翻转后余数落到高次项，截取前 n-m+1 项即可求出逆序商。
    vector<int> ar(a.rbegin(), a.rend()), br(b.rbegin(), b.rend());
    int k = n - m + 1;
    auto q = convolution_ntt({ar.begin(), ar.begin() + k}, poly_inv(br, k));
    q.resize(k);
    reverse(q.begin(), q.end());
    auto qb = convolution_ntt(q, b);
    vector<int> r(max(1, m - 1));
    for (int i = 0; i < m - 1; ++i) {
        int v = a[i] - (i < (int)qb.size() ? qb[i] : 0);
        r[i] = v < 0 ? v + NTT_MOD : v;
    }
    while (r.size() > 1 && r.back() == 0) r.pop_back();
    return {q, r};
}
vector<int> poly_ln(const vector<int>& a, int m) { // 要求 a[0] == 1
    if (m <= 0) return {};
    // 截断至前 m 项，避免 |a| >> m 时对无用高次项做 NTT。
    vector<int> b(a.begin(), a.begin() + min((int)a.size(), m));
    auto r = convolution_ntt(poly_deriv(b), poly_inv(b, m));
    r.resize(m - 1);
    r = poly_integ(r);
    r.resize(m);
    return r;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
