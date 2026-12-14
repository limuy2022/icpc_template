#include <bits/stdc++.h>
using namespace std;
// 返回秩 rank，无解返回 -1；ans 存一组特解（自由元取 0）
constexpr int REAL_GN = 1005;
int real_gauss(long double a[][REAL_GN + 1], int m, int n, long double ans[],
               long double eps = 1e-9L) {
    int row = 0;
    static int where[REAL_GN];
    fill_n(where, n, -1);
    for (int col = 0; col < n && row < m; ++col) {
        int piv = row;
        // 选绝对值最大的主元，减轻除以极小数造成的误差放大。
        for (int i = row + 1; i < m; ++i)
            if (fabsl(a[i][col]) > fabsl(a[piv][col])) piv = i;
        if (fabsl(a[piv][col]) <= eps) continue;
        if (row != piv) swap_ranges(a[row], a[row] + n + 1, a[piv]);
        long double inv = 1.0L / a[row][col];
        for (int j = col; j <= n; ++j) a[row][j] *= inv;
        for (int i = 0; i < m; ++i)
            if (i != row && fabsl(a[i][col]) > eps) {
                long double f = a[i][col];
                for (int j = col; j <= n; ++j) a[i][j] -= f * a[row][j];
            }
        where[col] = row++;
    }
    for (int i = row; i < m; ++i)
        if (fabsl(a[i][n]) > eps) return -1;
    fill_n(ans, n, 0);
    for (int col = 0; col < n; ++col)
        if (where[col] != -1) ans[col] = a[where[col]][n];
    return row;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
