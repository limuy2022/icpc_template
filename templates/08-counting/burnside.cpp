#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
ll unlabeled_simple_graphs(int n, ll p) { // p prime, p > n
    constexpr int BURN_N = 105;
    static ll fac[BURN_N];
    fac[0] = 1;
    for (int i = 1; i <= n; ++i) fac[i] = mul_mod(fac[i - 1], i, p);
    static int cycles[BURN_N], cnt[BURN_N];
    int top = 0;
    ll answer = 0;
    auto dfs = [&](auto&& self, int left, int smallest) -> void {
        if (left == 0) {
            ll orbit = 0, z = 1;
            fill_n(cnt + 1, n, 0);
            for (int i = 0; i < top; ++i) {
                int a = cycles[i];
                ++cnt[a];
                z = mul_mod(z, a, p);
                // 同一置换环内按环距分边轨道，两个环之间有 gcd(a,b) 个轨道。
                orbit += a / 2;
                for (int j = 0; j < i; ++j) orbit += gcd(a, cycles[j]);
            }
            // 相同长度的环可以互换，分母还要乘各重数的阶乘。
            for (int j = 1; j <= n; j++) z = mul_mod(z, fac[cnt[j]], p);
            ll term = mul_mod(pow_mod(2, orbit, p), pow_mod(z, p - 2, p), p);
            answer = norm((i128)answer + term, p);
            return;
        }
        for (int a = smallest; a <= left; ++a) {
            cycles[top++] = a;
            self(self, left - a, a);
            --top;
        }
    };
    dfs(dfs, n, 1);
    return answer;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
