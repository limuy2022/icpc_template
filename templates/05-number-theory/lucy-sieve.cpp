#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
ll prime_count(ll n) { // n >= 0; O(n^{3/4} / log n)
    if (n < 2) return 0;
    int s = (int)sqrtl((long double)n);
    while ((ll)(s + 1) * (s + 1) <= n) ++s;
    while ((ll)s * s > n) --s;
    constexpr int LUCY_N = 1000005; // sqrt(n) < LUCY_N，整商至多两倍
    static ll vals[2 * LUCY_N], g[2 * LUCY_N];
    static int id1[LUCY_N], id2[LUCY_N];
    int cnt = 0;
    auto idx = [&](ll v) { return v <= s ? id1[v] : id2[n / v]; };
    // 只存 n 的不同整商，小值直接索引，大值按 n/v 索引。
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll v = n / l;
        r = n / v;
        (v <= s ? id1[v] : id2[n / v]) = cnt;
        vals[cnt] = v, g[cnt++] = v - 1;
        if (r == n) break;
    }
    for (ll p = 2; p <= s; ++p) {
        ll before = g[id1[p - 1]];
        if (g[id1[p]] == before) continue;
        ll p2 = p * p;
        // 从大到小更新，保证读取的较小商仍是筛掉 p 之前的值。
        for (int i = 0; i < cnt && vals[i] >= p2; ++i)
            g[i] -= g[idx(vals[i] / p)] - before;
    }
    return g[0];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
