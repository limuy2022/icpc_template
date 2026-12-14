#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
// Garner 混合进制：由两两互素模数 m[i] 与余数 r[i]，求最小非负解 mod M
ll garner_mod(const vector<ll>& r, const vector<ll>& m, ll M) {
    int n = (int)r.size();
    constexpr int GARNER_N = 2005;
    static ll k[GARNER_N], val[GARNER_N];
    fill_n(k, n + 1, 1), fill_n(val, n + 1, 0);
    // 第 i 轮用前 i 个模数之积作位权，求下一位混合进制数字。
    for (int i = 0; i < n; ++i) {
        ll x = (r[i] - val[i]) % m[i];
        if (x < 0) x += m[i];
        ll inv = 0, y = 0;
        exgcd(k[i], m[i], inv, y);
        inv = (inv % m[i] + m[i]) % m[i];
        ll t = mul_mod(x, inv, m[i]);
        for (int j = i + 1; j < n; ++j) {
            val[j] = (val[j] + mul_mod(k[j], t, m[j])) % m[j];
            k[j] = mul_mod(k[j], m[i], m[j]);
        }
        // 最后一槽只对 M 累加，不在模 M 下求逆。
        val[n] = (val[n] + mul_mod(k[n], t, M)) % M;
        k[n] = mul_mod(k[n], m[i], M);
    }
    return val[n];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
