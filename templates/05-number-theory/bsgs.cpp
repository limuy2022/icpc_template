#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
struct BsgsHash {
    size_t operator()(u64 x) const {
        static const u64 S = random_device{}();
        x += S + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
};
ll bsgs_coprime(ll a, ll b, ll m) {
    a = norm(a, m);
    b = norm(b, m);
    if (m == 1 || b == 1) return 0;
    ll t = (ll)sqrtl((long double)m) + 1;
    unordered_map<ll, ll, BsgsHash> baby;
    baby.reserve(t * 2);
    ll cur = b;
    // 令指数为 i*t-j，先存 b*a^j，再枚举 a^(i*t) 查表。
    for (ll j = 0; j < t; ++j) {
        baby[cur] = j; // 保留最大 j，使 i*t - j 最小
        cur = mul_mod(cur, a, m);
    }
    ll step = pow_mod(a, t, m);
    cur = 1;
    for (ll i = 1; i <= t; ++i) {
        cur = mul_mod(cur, step, m);
        auto it = baby.find(cur);
        if (it != baby.end()) return (ll)((i128)i * t - it->second);
    }
    return -1;
}
ll discrete_log(ll a, ll b, ll m) {
    a = norm(a, m);
    b = norm(b, m);
    ll k = 0, c = 1 % m;
    while (true) {
        if (c == b) return k;
        ll g = gcd(a, m);
        if (g == 1) break;
        // 左侧含因子 g，右侧不能整除就无解，否则约去并累计指数。
        if (b % g) return -1;
        m /= g;
        b /= g;
        c = mul_mod(c, a / g, m);
        ++k;
    }
    ll tail = bsgs_coprime(a, mul_mod(b, inverse(c, m), m), m);
    return tail == -1 ? -1 : tail + k;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
