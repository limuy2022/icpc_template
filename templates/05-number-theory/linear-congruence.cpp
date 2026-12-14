#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
// 解 ax == b (mod m)，返回 {最小非负解, 周期}，无解返回 {-1, -1}
pair<ll, ll> linear_congruence(ll a, ll b, ll m) {
    a = norm(a, m);
    b = norm(b, m);
    ll g = gcd(a, m);
    // g 整除 b 才有解，约去 g 后 a/g 在模 m/g 下可逆。
    if (b % g) return {-1, -1};
    ll period = m / g;
    return {mul_mod(b / g, inverse(a / g, period), period), period};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
