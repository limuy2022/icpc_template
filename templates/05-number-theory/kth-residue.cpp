#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#include "miller-rabin.cpp"
#include "pollard-rho.cpp"
#include "bsgs.cpp"
#endif // PDF: endhide
// 1) 高次剩余：求 x^k == a (mod p)（p 为奇素数），无解返回 -1
ll kth_residue(ll k, ll a, ll p) {
    a = norm(a, p);
    if (a == 0) return 0;
    vector<u64> fac;
    factor((u64)(p - 1), fac);
    sort(fac.begin(), fac.end());
    fac.erase(unique(fac.begin(), fac.end()), fac.end());
    ll g = 2;
    for (;; ++g) {
        bool ok = true;
        for (u64 q : fac)
            if (pow_mod(g, (p - 1) / (ll)q, p) == 1) {
                ok = false;
                break;
            }
        if (ok) break;
    }
    ll c = bsgs_coprime(pow_mod(g, k, p), a, p);
    return c == -1 ? -1 : pow_mod(g, c, p);
}
// 2) Garner 混合进制：由两两互素模数 m[i] 与余数 r[i]，求最小非负解 mod M
ll garner_mod(const vector<ll>& r, const vector<ll>& m, ll M) {
    int n = (int)r.size();
    vector<ll> k(n + 1, 1), val(n + 1, 0);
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
        val[n] = (val[n] + mul_mod(k[n], t, M)) % M;
        k[n] = mul_mod(k[n], m[i], M);
    }
    return val[n];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
