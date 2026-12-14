#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
// fac/ifac 预处理到 0..p-1（p 为小质数，可直接 64 位乘法）
ll lucas(u64 n, u64 k, ll p, const ll fac[], const ll ifac[]) {
    ll ans = 1;
    // 逐位相乘 C(a,b)，任一位 b>a 时答案为 0。
    while (n || k) {
        ll a = n % p, b = k % p;
        if (b > a) return 0;
        ans = ans * fac[a] % p * ifac[b] % p * ifac[a - b] % p;
        n /= p;
        k /= p;
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
