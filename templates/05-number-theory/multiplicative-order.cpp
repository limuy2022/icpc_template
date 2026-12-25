#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
ll multiplicative_order(ll a, ll m, ll phi_m, const vector<ll>& prime_divisors) {
    a = norm(a, m); // 先归一化，避免 a == LLONG_MIN 在 gcd 内溢出
    if (gcd(a, m) != 1) return -1;
    ll order = phi_m;
    // 阶整除欧拉函数值，逐个试除质因子，只保留必需的幂次。
    for (ll q : prime_divisors)
        while (order % q == 0 && pow_mod(a, order / q, m) == 1) order /= q;
    return order;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
