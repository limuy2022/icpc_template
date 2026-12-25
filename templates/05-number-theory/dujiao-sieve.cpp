#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#include "linear-sieve.cpp"
#endif // PDF: endhide
struct DujiaoHash {
    size_t operator()(u64 x) const {
        static const u64 r = ((u64)random_device{}() << 32) ^ random_device {}();
        x += r + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
};
ll small_phi[SIEVE_MAX + 1], small_mu[SIEVE_MAX + 1];
unordered_map<ll, pair<i128, i128>, DujiaoHash> memo;
void dujiao_init() {
    memo.clear(), memo.reserve(1 << 14);
    for (int i = 1; i <= sieve_limit; ++i) {
        small_phi[i] = small_phi[i - 1] + phi[i];
        small_mu[i] = small_mu[i - 1] + mu[i];
    }
}
pair<i128, i128> dujiao_sum(ll n) {
    if (n <= sieve_limit) return {small_phi[n], small_mu[n]};
    auto it = memo.find(n);
    if (it != memo.end()) return it->second;
    i128 a = (i128)n * ((i128)n + 1) / 2, b = 1;
    // 单独移出除数 1 的未知前缀和，其余按相同整商合并。
    for (ll l = 2, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q;
        auto [x, y] = dujiao_sum(q);
        a -= (i128)(r - l + 1) * x;
        b -= (i128)(r - l + 1) * y;
        if (r == n) break;
    }
    return memo[n] = {a, b};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
