#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "fft.cpp"
#include "ntt.cpp"
#endif // PDF: endhide
// 拆系数 FFT（任意模数卷积 MTT，mod <= 10^9+7），O(n log n)
vector<int> convolution_mtt(const vector<int>& a, const vector<int>& b, int mod) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    // 按 15 位拆高低段，分别算低位积、交叉项和高位积再还原。
    const int B = 32768;
    constexpr int MTT_N = 1 << 20;
    static C a0[MTT_N], a1[MTT_N], b0[MTT_N], b1[MTT_N];
    for (auto a : {a0, a1, b0, b1}) fill_n(a, n, C{});
    for (int i = 0; i < (int)a.size(); ++i)
        a0[i] = {(double)(a[i] & 32767), 0}, a1[i] = {(double)(a[i] >> 15), 0};
    for (int i = 0; i < (int)b.size(); ++i)
        b0[i] = {(double)(b[i] & 32767), 0}, b1[i] = {(double)(b[i] >> 15), 0};
    for (auto a : {a0, a1, b0, b1}) fft(a, n, 1);
    for (int i = 0; i < n; ++i) {
        // 先暂存交叉项，再用原频域数组存低位积、高位积和交叉项。
        C cross = a0[i] * b1[i] + a1[i] * b0[i];
        a0[i] = a0[i] * b0[i], a1[i] = a1[i] * b1[i], b0[i] = cross;
    }
    for (auto a : {a0, a1, b0}) fft(a, n, -1);
    vector<int> res(need);
    for (int i = 0; i < need; ++i) {
        long long x0 = llround(a0[i].x) % mod;
        long long x1 = llround(b0[i].x) % mod;
        long long x2 = llround(a1[i].x) % mod;
        res[i] = (int)(((x0 + x1 * B + x2 * B % mod * B) % mod + mod) % mod);
    }
    return res;
}
// 多项式求逆：求 b 使 a * b == 1 (mod x^m)，模 NTT_MOD，要求 a[0] != 0
vector<int> poly_inv(const vector<int>& a, int m) {
    vector<int> b = {ntt_pow(a[0], NTT_MOD - 2)};
    // 更新 b 为 b*(2-a*b)，误差 1-a*b 变成原来的平方。
    for (int len = 1; len < m; len <<= 1) {
        int lim = len << 2;
        vector<int> f(a.begin(), a.begin() + min((int)a.size(), len << 1)), g = b;
        f.resize(lim), g.resize(lim);
        ntt(f, 1), ntt(g, 1);
        for (int i = 0; i < lim; ++i)
            g[i] = (int)((2 - 1LL * f[i] * g[i] % NTT_MOD + NTT_MOD) % NTT_MOD * g[i] %
                         NTT_MOD);
        ntt(g, -1);
        b.assign(g.begin(), g.begin() + min(m, len << 1));
    }
    b.resize(m);
    return b;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
