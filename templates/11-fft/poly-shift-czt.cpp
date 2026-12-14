#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "ntt.cpp"
#endif // PDF: endhide
// 多项式平移：求 g(x) = f(x + c) mod NTT_MOD，O(n log n)
vector<int> poly_taylor_shift(const vector<int>& f, int c) {
    int n = (int)f.size();
    vector<int> fac(n + 1, 1), invf(n + 1, 1);
    for (int i = 1; i <= n; ++i) fac[i] = (int)(1LL * fac[i - 1] * i % NTT_MOD);
    invf[n] = ntt_pow(fac[n], NTT_MOD - 2);
    for (int i = n; i >= 1; --i) invf[i - 1] = (int)(1LL * invf[i] * i % NTT_MOD);
    vector<int> a(n), b(n);
    long long pw = 1;
    // 用阶乘拆开二项式系数，倒置一侧就能用卷积算出平移后的系数。
    for (int i = 0; i < n; ++i) {
        a[n - 1 - i] = (int)(1LL * f[i] * fac[i] % NTT_MOD);
        b[i] = (int)(pw * invf[i] % NTT_MOD);
        pw = pw * c % NTT_MOD;
    }
    auto conv = convolution_ntt(a, b);
    vector<int> g(n);
    for (int i = 0; i < n; ++i) g[i] = (int)(1LL * conv[n - 1 - i] * invf[i] % NTT_MOD);
    return g;
}
// 连续点值平移：已知 deg < n 的 f(0..n-1)，求 f(c..c+m-1)（要求 c >= n 或不在 0..n-1 内）
vector<int> poly_value_shift(const vector<int>& y, int m, int c) {
    int n = (int)y.size() - 1; // deg <= n
    vector<int> fac(n + 1, 1), invf(n + 1, 1);
    for (int i = 1; i <= n; ++i) fac[i] = (int)(1LL * fac[i - 1] * i % NTT_MOD);
    invf[n] = ntt_pow(fac[n], NTT_MOD - 2);
    for (int i = n; i >= 1; --i) invf[i - 1] = (int)(1LL * invf[i] * i % NTT_MOD);
    vector<int> a(n + 1), b(n + m);
    for (int i = 0; i <= n; ++i) {
        long long v = 1LL * y[i] * invf[i] % NTT_MOD * invf[n - i] % NTT_MOD;
        if ((n - i) & 1) v = (NTT_MOD - v) % NTT_MOD;
        a[i] = (int)v;
    }
    for (int i = 0; i < n + m; ++i) {
        int d = ((c - n + i) % NTT_MOD + NTT_MOD) % NTT_MOD;
        b[i] = ntt_pow(d, NTT_MOD - 2);
    }
    auto conv = convolution_ntt(a, b);
    vector<int> res(m);
    long long prod = 1;
    for (int i = 0; i <= n; ++i)
        prod = prod * (((c - i) % NTT_MOD + NTT_MOD) % NTT_MOD) % NTT_MOD;
    for (int k = 0; k < m; ++k) {
        res[k] = (int)(prod * conv[n + k] % NTT_MOD);
        prod = prod * (((c + k + 1) % NTT_MOD + NTT_MOD) % NTT_MOD) % NTT_MOD;
        prod = prod *
               ntt_pow(((c + k - n) % NTT_MOD + NTT_MOD) % NTT_MOD, NTT_MOD - 2) %
               NTT_MOD;
    }
    return res;
}
// Chirp Z 变换（Bluestein）：求 f(c^0), f(c^1), ..., f(c^{m-1}) mod NTT_MOD（c != 0）
vector<int> chirp_z(const vector<int>& f, int c, int m) {
    int n = (int)f.size(), L = n + m;
    int invc = ntt_pow(c, NTT_MOD - 2);
    vector<int> a(n), b(L);
    // 令 T(i)=i*(i-1)/2，利用 i*k=T(i+k)-T(i)-T(k) 化为卷积。
    for (int i = 0; i < n; ++i)
        a[n - 1 - i] =
            (int)(1LL * f[i] * ntt_pow(invc, 1LL * i * (i - 1) / 2 % (NTT_MOD - 1)) %
                  NTT_MOD);
    for (int i = 0; i < L; ++i)
        b[i] = ntt_pow(c, 1LL * i * (i - 1) / 2 % (NTT_MOD - 1));
    auto conv = convolution_ntt(a, b);
    vector<int> res(m);
    for (int k = 0; k < m; ++k)
        res[k] = (int)(1LL * conv[n - 1 + k] *
                       ntt_pow(invc, 1LL * k * (k - 1) / 2 % (NTT_MOD - 1)) % NTT_MOD);
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
