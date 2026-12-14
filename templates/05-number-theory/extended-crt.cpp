#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
// 原地合并 x == r (mod M) 与 x == a (mod m)，无解返回 false
bool crt_merge(ll& r, ll& M, ll a, ll m) {
    r = norm(r, M);
    a = norm(a, m);
    ll x, y, g = exgcd(M, m, x, y);
    i128 diff = (i128)a - r;
    // 两个余数之差必须是模数最大公约数的倍数。
    if (diff % g) return false;
    ll q = m / g;
    ll step = norm((diff / g) * x, q);
    M = (ll)((i128)M * q); // 合并后模数须不超 long long
    r = norm((i128)r + (i128)(M / q) * step, M);
    return true;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
