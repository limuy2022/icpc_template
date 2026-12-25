#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "ntt.cpp"
#endif // PDF: endhide
void poly_fac(int n, vector<int>& fac, vector<int>& invf) {
    fac.assign(n + 1, 1), invf.assign(n + 1, 1);
    for (int i = 1; i <= n; ++i) fac[i] = (int)(1LL * fac[i - 1] * i % NTT_MOD);
    invf[n] = ntt_pow(fac[n], NTT_MOD - 2);
    for (int i = n; i >= 1; --i) invf[i - 1] = (int)(1LL * invf[i] * i % NTT_MOD);
}
// 多项式平移：求 g(x) = f(x + c) mod NTT_MOD，O(n log n)
vector<int> poly_taylor_shift(const vector<int>& f, int c) {
    int n = (int)f.size();
    if (!n) return {};
    long long cc = (1LL * c % NTT_MOD + NTT_MOD) % NTT_MOD, pw = 1;
    vector<int> fac, invf, a(n), b(n), g(n);
    poly_fac(n, fac, invf);
    // 用阶乘拆开二项式系数，倒置一侧就能用卷积算出平移后的系数。
    for (int i = 0; i < n; ++i, pw = pw * cc % NTT_MOD)
        a[n - 1 - i] = (int)(1LL * f[i] * fac[i] % NTT_MOD),
                  b[i] = (int)(pw * invf[i] % NTT_MOD);
    auto conv = convolution_ntt(a, b);
    for (int i = 0; i < n; ++i) g[i] = (int)(1LL * conv[n - 1 - i] * invf[i] % NTT_MOD);
    return g;
}
// 连续点值平移：已知 deg < n 的 f(0..n-1)，求 f(c..c+m-1)（支持任意整数 c）
vector<int> poly_value_shift(const vector<int>& y, int m, int c) {
    if (y.empty() || m <= 0) return vector<int>(max(0, m), 0);
    int n = (int)y.size() - 1, L = n + m; // deg <= n
    long long cc = (1LL * c % NTT_MOD + NTT_MOD) % NTT_MOD;
    vector<int> fac, invf, a(n + 1), b(L), d(L), pre(L + 1, 1), invp(L + 1), res(m);
    poly_fac(n, fac, invf);
    for (int i = 0; i <= n; ++i) {
        long long v = 1LL * y[i] * invf[i] % NTT_MOD * invf[n - i] % NTT_MOD;
        a[i] = (int)(((n - i) & 1) ? (NTT_MOD - v) % NTT_MOD : v);
    }
    // 跳过零因子做线性批量求逆；落回 0..n 的点直接取 y，其余用前缀积还原。
    for (int i = 0; i < L; ++i) {
        d[i] = (int)(((cc - n + i) % NTT_MOD + NTT_MOD) % NTT_MOD);
        pre[i + 1] = d[i] ? (int)(1LL * pre[i] * d[i] % NTT_MOD) : pre[i];
    }
    invp[L] = ntt_pow(pre[L], NTT_MOD - 2);
    for (int i = L; i >= 1; --i) {
        invp[i - 1] = d[i - 1] ? (int)(1LL * invp[i] * d[i - 1] % NTT_MOD) : invp[i];
        b[i - 1] = d[i - 1] ? (int)(1LL * pre[i - 1] * invp[i] % NTT_MOD) : 0;
    }
    auto conv = convolution_ntt(a, b);
    for (int k = 0; k < m; ++k) {
        int x = (int)((cc + k) % NTT_MOD);
        res[k] = x <= n ? y[x]
                        : (int)(1LL * pre[k + n + 1] * invp[k] % NTT_MOD * conv[n + k] %
                                NTT_MOD);
    }
    return res;
}
// Chirp Z 变换（Bluestein）：求 f(c^0), f(c^1), ..., f(c^{m-1}) mod NTT_MOD
vector<int> chirp_z(const vector<int>& f, int c, int m) {
    if (f.empty() || m <= 0) return vector<int>(max(0, m), 0);
    c = (int)((1LL * c % NTT_MOD + NTT_MOD) % NTT_MOD);
    if (!c) {
        long long s = 0;
        for (int x : f) s += x;
        vector<int> res(m, (f[0] % NTT_MOD + NTT_MOD) % NTT_MOD);
        return res[0] = (int)((s % NTT_MOD + NTT_MOD) % NTT_MOD), res;
    }
    int n = (int)f.size(), L = n + m, invc = ntt_pow(c, NTT_MOD - 2);
    auto tri = [](int x) { return 1LL * x * (x - 1) / 2 % (NTT_MOD - 1); };
    vector<int> a(n), b(L), res(m);
    // 令 T(i)=i*(i-1)/2，利用 i*k=T(i+k)-T(i)-T(k) 化为卷积。
    for (int i = 0; i < n; ++i)
        a[n - 1 - i] = (int)(1LL * f[i] * ntt_pow(invc, tri(i)) % NTT_MOD);
    for (int i = 0; i < L; ++i) b[i] = ntt_pow(c, tri(i));
    auto conv = convolution_ntt(a, b);
    for (int k = 0; k < m; ++k)
        res[k] = (int)(1LL * conv[n - 1 + k] * ntt_pow(invc, tri(k)) % NTT_MOD);
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
