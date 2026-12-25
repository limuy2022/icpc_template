#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../15-data-structures/fenwick.cpp"
#endif // PDF: endhide

namespace MultisetCantorAny {
int cnt[BIT::BIT_N];

// 任意正模数（支持合数与 mod <= n；mod <= 1e12 试除分解）多重集康托展开
ll rank_any(int n, const int a[], int m, ll mod) {
    if (n <= 1 || mod == 1) return 0;
    ll ps[20], tmp = mod, val = 1, ans = 0;
    int pk = 0, pw[20]{};
    for (ll d = 2; d * d <= tmp; ++d)
        if (tmp % d == 0) {
            ps[pk++] = d;
            while (tmp % d == 0) tmp /= d;
        }
    if (tmp > 1) ps[pk++] = tmp;
    // 将乘除拆成 mod 的素因子指数 pw[] 与互质部分 val，避免非互质除法。
    auto apply = [&](ll x, int sgn) {
        for (int j = 0; j < pk; ++j)
            while (x % ps[j] == 0) x /= ps[j], pw[j] += sgn;
        val = mul_mod(val, sgn > 0 ? x % mod : inverse(x, mod), mod);
    };
    fill_n(cnt + 1, m, 0);
    BIT::init(m);
    for (int i = 1; i <= n; ++i) ++cnt[a[i]], apply(i, 1);
    for (int v = 1; v <= m; ++v) {
        if (!cnt[v]) continue;
        BIT::add(v, cnt[v]);
        for (int t = 2; t <= cnt[v]; ++t) apply(t, -1);
    }
    for (int i = 1; i <= n; ++i) {
        apply(n - i + 1, -1);
        if (ll less = BIT::sum(a[i] - 1)) {
            ll u = less, cur = val;
            for (int j = 0; j < pk; ++j) {
                int e = pw[j];
                while (u % ps[j] == 0) u /= ps[j], ++e;
                // 单步贡献必为整数，合并 less 后指数 e >= 0 恒成立。
                cur = mul_mod(cur, pow_mod(ps[j], e, mod), mod);
            }
            ans = norm((i128)ans + mul_mod(cur, u % mod, mod), mod);
        }
        apply(cnt[a[i]], 1);
        --cnt[a[i]];
        BIT::add(a[i], -1);
    }
    return ans;
}
} // namespace MultisetCantorAny

#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
