#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 1) 任意正模数行列式（辗转相除消元，O(n^3 + n^2 log M)，0-based）
constexpr int CP_N = 505;
ll det_any_mod(ll a[][CP_N], int n, ll mod) {
    ll det = 1 % mod;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) a[i][j] = norm(a[i][j], mod);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            // 模数可为合数，逐行辗转相除代替除以主元。
            while (a[j][i]) {
                ll t = a[i][i] / a[j][i];
                if (t)
                    for (int k = i; k < n; ++k)
                        a[i][k] = norm((i128)a[i][k] - mul_mod(t, a[j][k], mod), mod);
                swap_ranges(a[i] + i, a[i] + n, a[j] + i), det = (mod - det) % mod;
            }
        }
        if (!a[i][i]) return 0;
        det = mul_mod(det, a[i][i], mod);
    }
    return det;
}
// 2) 矩阵特征多项式 det(xI - A) mod p（Hessenberg 约化 + DP，O(n^3)，p 为素数）
const ll* char_poly(ll a[][CP_N], int n, ll p) {
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) a[i][j] = norm(a[i][j], p);
    // 行变换配套做逆列变换，保持相似，特征多项式不变。
    for (int j = 0; j < n - 2; ++j) {
        int piv = -1;
        for (int i = j + 1; i < n; ++i)
            if (a[i][j]) {
                piv = i;
                break;
            }
        if (piv == -1) continue;
        if (piv != j + 1) {
            swap_ranges(a[piv], a[piv] + n, a[j + 1]);
            for (int i = 0; i < n; ++i) swap(a[i][piv], a[i][j + 1]);
        }
        ll inv = pow_mod(a[j + 1][j], p - 2, p);
        for (int i = j + 2; i < n; ++i) {
            if (!a[i][j]) continue;
            ll f = mul_mod(a[i][j], inv, p);
            for (int k = j; k < n; ++k)
                a[i][k] = norm((i128)a[i][k] - mul_mod(f, a[j + 1][k], p), p);
            for (int k = 0; k < n; ++k)
                a[k][j + 1] = norm((i128)a[k][j + 1] + mul_mod(f, a[k][i], p), p);
        }
    }
    static ll dp[CP_N + 1][CP_N + 1];
    dp[0][0] = 1 % p;
    for (int i = 1; i <= n; ++i) {
        fill_n(dp[i], i + 1, 0);
        for (int k = 0; k < i; ++k) {
            dp[i][k + 1] = norm((i128)dp[i][k + 1] + dp[i - 1][k], p);
            dp[i][k] =
                norm((i128)dp[i][k] - mul_mod(a[i - 1][i - 1], dp[i - 1][k], p), p);
        }
        ll prod = 1;
        for (int j = i - 1; j >= 1; --j) {
            prod = mul_mod(prod, a[j][j - 1], p);
            ll c = mul_mod(prod, a[j - 1][i - 1], p);
            if (!c) continue;
            for (int k = 0; k < j; ++k)
                dp[i][k] = norm((i128)dp[i][k] - mul_mod(c, dp[j - 1][k], p), p);
        }
    }
    return dp[n];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
