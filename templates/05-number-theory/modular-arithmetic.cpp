#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
using u64 = unsigned long long;
using u128 = __uint128_t;
// PDF: hide
ll norm(i128 x, ll m) { // m >= 1
    x %= m;
    return (ll)(x < 0 ? x + m : x);
}
// m < 2^31 可直接写 a * b % m 提速
ll mul_mod(ll a, ll b, ll m) {
    return norm((i128)a * b, m);
}
ll pow_mod(ll a, u64 e, ll m) {
    ll r = 1 % m;
    a = norm(a, m);
    for (; e; e >>= 1, a = mul_mod(a, a, m))
        if (e & 1) r = mul_mod(r, a, m);
    return r;
}
// PDF: endhide
ll exgcd(ll a, ll b, ll& x, ll& y) { // a,b >= 0
    // 递归求出 b 与 a%b 的系数，代回 a%b=a-(a/b)*b。
    if (!b) return x = 1, y = 0, a;
    ll g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}
ll inverse(ll a, ll m) { // -1 表示无逆元
    if (m == 1) return 0;
    ll x, y;
    if (exgcd(norm(a, m), m, x, y) != 1) return -1;
    return norm(x, m);
}
i128 floor_div(i128 a, i128 b) { // b > 0
    return a / b - (a % b < 0);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
