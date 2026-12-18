#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../15-data-structures/fenwick.cpp"
#endif // PDF: endhide

namespace MultisetCantor {
int cnt[BIT::BIT_N];
ll fac[BIT::BIT_N];

// 质数模（mod > n）多重集康托展开：a[1..n] 值域 1..m，返回 0-based 排名
ll rank_prime(int n, const int a[], int m, ll mod) {
    if (n <= 1 || mod == 1) return 0;
    fill_n(cnt + 1, m, 0);
    BIT::init(m);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i) fac[i] = mul_mod(fac[i - 1], i, mod);
    for (int i = 1; i <= n; ++i) ++cnt[a[i]];
    ll den = 1, ans = 0;
    for (int v = 1; v <= m; ++v)
        if (cnt[v]) BIT::add(v, cnt[v]), den = mul_mod(den, fac[cnt[v]], mod);
    ll inv_d = pow_mod(den, mod - 2, mod);
    for (int i = 1; i <= n; ++i) {
        ll less = BIT::sum(a[i] - 1);
        ans = (ans + (i128)less * fac[n - i] % mod * inv_d) % mod;
        // 删去 a[i] 后分母从 cnt! 变为 (cnt-1)!，逆元乘回 cnt 即可。
        inv_d = mul_mod(inv_d, cnt[a[i]], mod);
        --cnt[a[i]];
        BIT::add(a[i], -1);
    }
    return ans;
}

// 计算多重集排列数，超过 lim 时截断为 lim（边乘边除防溢出）
i128 multiset_ways(int m, const int c[], i128 lim) {
    i128 res = 1;
    int sum = 0;
    for (int v = 1; v <= m; ++v)
        for (int t = 1; t <= c[v]; ++t) {
            res = res * (++sum) / t;
            if (res >= lim) return lim;
        }
    return res;
}

// 多重集逆康托：由 init_cnt[1..m] 与 0-based 排名 k 还原 out[1..n]
bool kth_perm(int n, const int init_cnt[], int m, ll k, int out[]) {
    if (k < 0) return false;
    for (int v = 1; v <= m; ++v) cnt[v] = init_cnt[v];
    if (multiset_ways(m, cnt, (i128)k + 1) <= k) return false;
    for (int i = 1; i <= n; ++i)
        for (int v = 1; v <= m; ++v) {
            if (!cnt[v]) continue;
            --cnt[v];
            i128 w = multiset_ways(m, cnt, (i128)k + 1);
            if (k < w) {
                out[i] = v;
                break;
            }
            k -= (ll)w;
            ++cnt[v];
        }
    return true;
}
} // namespace MultisetCantor

#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
