#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#include "miller-rabin.cpp"
#endif // PDF: endhide
u64 pollard_rho(u64 n) {
    static mt19937_64 rng(random_device{}());
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    u64 c = rng() % (n - 1) + 1;
    auto f = [=](u64 x) { return ((u128)x * x + c) % n; };
    u64 s = 0, t = 0;
    for (u64 goal = 1;; goal <<= 1, s = t) {
        u64 val = 1;
        // 每轮固定一个端点，另一端前进的步数按轮翻倍。
        for (u64 step = 1; step <= goal; ++step) {
            t = f(t);
            val = (u128)val * (t > s ? t - s : s - t) % n;
            if (val == 0) return n;
            // 将多次差值乘积一起求 gcd，减少昂贵的取模次数。
            if (step % 127 == 0) {
                u64 d = gcd(val, n);
                if (d > 1) return d;
            }
        }
        u64 d = gcd(val, n);
        if (d > 1) return d;
    }
}
u64 rho(u64 n) {
    u64 d;
    do {
        d = pollard_rho(n);
    } while (d == n);
    return d;
}
void factor(u64 n, vector<u64>& out) {
    if (n <= 1) return;
    if (is_prime(n)) {
        out.push_back(n);
        return;
    }
    u64 d = rho(n);
    factor(d, out);
    factor(n / d, out);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
