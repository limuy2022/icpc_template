#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 模质数 p 高斯消元：返回秩 rank，无解返回 -1；ans 存一组特解
constexpr int MOD_GN = 1005;
int mod_gauss(ll a[][MOD_GN + 1], int m, int n, ll p, ll ans[]) {
    int row = 0;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j <= n; ++j) a[i][j] = norm(a[i][j], p);
    static int where[MOD_GN];
    fill_n(where, n, -1);
    for (int col = 0; col < n && row < m; ++col) {
        int piv = row;
        while (piv < m && !a[piv][col]) ++piv;
        // 无主元的列对应自由变量，跳过此列但不消耗当前行。
        if (piv == m) continue;
        if (row != piv) swap_ranges(a[row], a[row] + n + 1, a[piv]);
        ll inv = pow_mod(a[row][col], p - 2, p);
        for (int j = col; j <= n; ++j) a[row][j] = (i128)a[row][j] * inv % p;
        for (int i = 0; i < m; ++i) {
            if (i == row || !a[i][col]) continue;
            ll f = p - a[i][col]; // p < 2^31 时去掉 (i128) 可大幅提速
            for (int j = col + 1; j <= n; ++j)
                a[i][j] = (a[i][j] + (i128)f * a[row][j]) % p;
            a[i][col] = 0;
        }
        where[col] = row++;
    }
    // 消元后剩余行左侧全零，常数非零即矛盾。
    for (int i = row; i < m; ++i)
        if (a[i][n]) return -1;
    fill_n(ans, n, 0);
    for (int col = 0; col < n; ++col)
        if (where[col] != -1) ans[col] = a[where[col]][n];
    return row;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
