#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
u64 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
u64 qpow(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    for (; e; e >>= 1, a = (u128)a * a % m)
        if (e & 1) r = (u128)r * a % m;
    return r;
}
bool is_prime(u64 n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    int s = __builtin_ctzll(n - 1);
    u64 d = (n - 1) >> s;
    // n-1 拆成奇数乘 2 的幂，从奇数次幂开始反复平方。
    for (u64 a : bases) {
        if (a % n == 0) continue;
        u64 x = qpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        // 初值不是 ±1 时，接下来 s-1 次平方中必须出现 -1。
        for (int r = 1; r < s && x != n - 1; ++r) x = (u128)x * x % n;
        if (x != n - 1) return false;
    }
    return true;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
