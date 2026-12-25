#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 1) 第一/二类斯特林数表（O(n^2)，模 p）与贝尔数 Bell[0..n]
constexpr int STIR_N = 1005, PART_N = 200005;
// type=1 插入已有环，type=2 加入已有块。两类共用表，需要并存时传不同数组。
void stirling(int n, ll p, int type, ll s[][STIR_N]) {
    for (int i = 0; i <= n; i++) fill_n(s[i], n + 1, 0);
    s[0][0] = 1 % p;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= i; j++)
            s[i][j] = norm(
                (i128)s[i - 1][j - 1] + (i128)(type == 1 ? i - 1 : j) * s[i - 1][j], p);
}
const ll* bell_numbers(int n, ll p) {
    static ll s[STIR_N][STIR_N], b[STIR_N];
    stirling(n, p, 2, s);
    fill_n(b, n + 1, 0);
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= i; j++) b[i] = norm((i128)b[i] + s[i][j], p);
    return b;
}
// B[1]=-1/2，p 为大于 n+1 的素数。倒序更新一行组合数。
const ll* bernoulli_numbers(int n, ll p) {
    static ll C[STIR_N + 1], B[STIR_N];
    fill_n(C, n + 2, 0);
    B[0] = C[0] = C[1] = 1;
    for (int m = 1; m <= n; m++) {
        for (int j = m + 1; j >= 1; --j) C[j] = norm((i128)C[j] + C[j - 1], p);
        ll s = 0;
        for (int k = 0; k < m; ++k) s = norm((i128)s + mul_mod(C[k], B[k], p), p);
        B[m] = mul_mod((p - s) % p, pow_mod(m + 1, p - 2, p), p);
    }
    return B;
}
// 3) 分拆数 p(0..n)（五边形数定理，O(n sqrt n)）
const ll* partition_numbers(int n, ll p) {
    static ll dp[PART_N];
    fill_n(dp, n + 1, 0);
    dp[0] = 1 % p;
    for (int i = 1; i <= n; ++i) {
        // 广义五边形数成对出现，按 k 的奇偶交替加减。
        for (int k = 1;; ++k) {
            int g1 = k * (3 * k - 1) / 2, g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            i128 sgn = (k & 1) ? 1 : -1;
            dp[i] = norm((i128)dp[i] + sgn * dp[i - g1], p);
            if (g2 <= i) dp[i] = norm((i128)dp[i] + sgn * dp[i - g2], p);
        }
    }
    return dp;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
