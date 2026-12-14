#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 1) 第一/二类斯特林数表（O(n^2)，模 p）与贝尔数 Bell[0..n]
vector<vector<ll>> stirling1(int n, ll p) {
    vector<vector<ll>> s(n + 1, vector<ll>(n + 1));
    s[0][0] = 1;
    // 新元素单独成环，或插到已有 i-1 个元素之一的后面。
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= i; ++j)
            s[i][j] = (s[i - 1][j - 1] + (i - 1) * s[i - 1][j]) % p;
    return s;
}
vector<vector<ll>> stirling2(int n, ll p) {
    vector<vector<ll>> s(n + 1, vector<ll>(n + 1));
    s[0][0] = 1;
    // 新元素单独成块，或放入已有 j 个非空块之一。
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= i; ++j) s[i][j] = (s[i - 1][j - 1] + j * s[i - 1][j]) % p;
    return s;
}
vector<ll> bell_numbers(int n, ll p) {
    auto s = stirling2(n, p);
    vector<ll> b(n + 1);
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= i; ++j) b[i] = (b[i] + s[i][j]) % p;
    return b;
}
// 2) 伯努利数 B[0..n]（O(n^2)，模素数 p，B[1] = -1/2）
vector<ll> bernoulli_numbers(int n, ll p) {
    vector<vector<ll>> C(n + 2, vector<ll>(n + 2));
    for (int i = 0; i <= n + 1; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % p;
    }
    vector<ll> B(n + 1);
    B[0] = 1;
    for (int m = 1; m <= n; ++m) {
        ll s = 0;
        for (int k = 0; k < m; ++k) s = (s + mul_mod(C[m + 1][k], B[k], p)) % p;
        B[m] = mul_mod((p - s) % p, pow_mod(m + 1, p - 2, p), p);
    }
    return B;
}
// 3) 分拆数 p(0..n)（五边形数定理，O(n sqrt n)）
vector<ll> partition_numbers(int n, ll p) {
    vector<ll> dp(n + 1);
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        // 广义五边形数成对出现，按 k 的奇偶交替加减。
        for (int k = 1;; ++k) {
            int g1 = k * (3 * k - 1) / 2, g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            ll sgn = (k & 1) ? 1 : p - 1;
            dp[i] = (dp[i] + sgn * dp[i - g1]) % p;
            if (g2 <= i) dp[i] = (dp[i] + sgn * dp[i - g2]) % p;
        }
    }
    return dp;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
