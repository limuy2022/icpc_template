#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 一般拉格朗日插值：给定 n 个点 (x[i], y[i]) 求 f(k) mod p，O(n^2)
ll lagrange(const vector<ll>& x, const vector<ll>& y, ll k, ll p) {
    int n = (int)x.size();
    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        ll num = norm(y[i], p), den = 1;
        for (int j = 0; j < n; ++j)
            if (i != j) {
                num = mul_mod(num, norm((i128)k - x[j], p), p);
                den = mul_mod(den, norm((i128)x[i] - x[j], p), p);
            }
        ans = norm((i128)ans + mul_mod(num, pow_mod(den, p - 2, p), p), p);
    }
    return ans;
}
// 连续点拉格朗日插值：已知 f(0)..f(n)（y 长 n+1），O(n) 求 f(k) mod p（p 为大质数）
ll lagrange_consecutive(const vector<ll>& y, ll k, ll p) {
    if (y.empty()) return 0;
    int n = (int)y.size() - 1;
    if (0 <= k && k <= n) return norm(y[k], p);
    constexpr int LAG_N = 200005;
    static ll pre[LAG_N], suf[LAG_N], ifac[LAG_N];
    pre[0] = suf[n + 1] = 1;
    // 连续插值点用前后缀积跳过第 i 项，避免除以可能为 0 的 k-i。
    for (int i = 0; i <= n; ++i) pre[i + 1] = mul_mod(pre[i], norm((i128)k - i, p), p);
    for (int i = n; i >= 0; --i) suf[i] = mul_mod(suf[i + 1], norm((i128)k - i, p), p);
    ll fac = 1;
    for (int i = 1; i <= n; ++i) fac = mul_mod(fac, i, p);
    ifac[n] = pow_mod(fac, p - 2, p);
    for (int i = n; i >= 1; --i) ifac[i - 1] = mul_mod(ifac[i], i, p);
    ll ans = 0;
    for (int i = 0; i <= n; ++i) {
        ll t = mul_mod(norm(y[i], p), pre[i], p);
        t = mul_mod(mul_mod(t, suf[i + 1], p), mul_mod(ifac[i], ifac[n - i], p), p);
        ans = norm((i128)ans + (((n - i) & 1) ? -t : t), p);
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
