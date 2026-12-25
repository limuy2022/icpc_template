#include <bits/stdc++.h>
using namespace std;
// Powerful Number 筛：sum_{i=1}^n f(i) = sum_{d is PN} h(d) * G(n/d)
// 示例：f(p^e) = p^e * (p^e - 1)，取 g(n) = n * phi(n) 或简单取 g(p^e) = p^e*(p-1)
// 此处示范通用框架：已知 f(p^e) 与容易求前缀和的 g(p^e)（满足 f(p) == g(p)）
long long pn_sieve(long long n, long long mod, function<long long(long long, int)> f_pe,
                   function<long long(long long, int)> g_pe,
                   function<long long(long long)> sum_g) {
    int sq = (int)sqrt((long double)n);
    constexpr int PN_N = 1000005; // sqrt(n) < PN_N
    static bool np[PN_N];
    static int pr[PN_N];
    fill_n(np, sq + 1, false);
    int cnt = 0;
    for (int i = 2; i <= sq; ++i) {
        if (!np[i]) pr[cnt++] = i;
        for (int j = 0; j < cnt; j++) {
            int p = pr[j];
            if (1LL * i * p > sq) break;
            np[i * p] = true;
            if (i % p == 0) break;
        }
    }
    long long ans = 0;
    auto md = [&](__int128_t x) -> long long {
        long long r = (long long)(x % mod);
        return r < 0 ? r + mod : r;
    };
    function<void(int, long long, long long)> dfs = [&](int idx, long long d,
                                                        long long hd) {
        ans = md((__int128_t)ans + (__int128_t)hd * md(sum_g(n / d)));
        for (int i = idx; i < cnt; ++i) {
            long long p = pr[i];
            if (d > n / p / p) break;
            // 正 long long 的质因子指数小于 63，递归各层分开保存。
            long long g[64], h[64];
            h[0] = 1 % mod;
            long long pe = p;
            for (int e = 1; pe <= n / d; ++e) {
                g[e] = md(g_pe(p, e));
                long long he = md(f_pe(p, e));
                for (int k = 1; k <= e; ++k)
                    he = md((__int128_t)he - (__int128_t)g[k] * h[e - k]);
                h[e] = he;
                // 一次幂系数已抵消，只递归枚举指数至少为 2 的质因子。
                if (e >= 2 && he) dfs(i + 1, d * pe, md((__int128_t)hd * he));
                if (pe > n / d / p) break;
                pe *= p;
            }
        }
    };
    dfs(0, 1, 1 % mod);
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
