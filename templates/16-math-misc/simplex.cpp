#include <bits/stdc++.h>
using namespace std;
// 单纯形法（标准型：max c^T x, s.t. A x <= b, x >= 0）
// 返回值：1 有最优解（最优值写入 ans，解写入 x），0 无解，-1 无界
constexpr int LP_N = 1005;
int simplex(int m, int n, const double A[][LP_N], const double b[], const double c[],
            double& ans, double x[]) {
    const double EPS = 1e-9;
    static double D[LP_N][LP_N];
    static int B[LP_N], N[LP_N];
    fill_n(D[m], n + 2, 0), fill_n(D[m + 1], n + 2, 0);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) D[i][j] = A[i][j];
        B[i] = n + i, D[i][n] = -1, D[i][n + 1] = b[i];
    }
    for (int j = 0; j < n; ++j) N[j] = j, D[m][j] = -c[j];
    N[n] = -1, D[m + 1][n] = 1;
    auto pivot = [&](int r, int s) {
        double inv = 1.0 / D[r][s];
        for (int i = 0; i < m + 2; ++i)
            if (i != r && fabs(D[i][s]) > EPS)
                for (int j = 0; j < n + 2; ++j)
                    if (j != s) D[i][j] -= D[r][j] * D[i][s] * inv;
        for (int j = 0; j < n + 2; ++j) D[r][j] *= inv;
        for (int i = 0; i < m + 2; ++i) D[i][s] *= -inv;
        D[r][s] = inv;
        swap(B[r], N[s]);
    };
    auto solve = [&](int phase) {
        int x_row = phase == 1 ? m + 1 : m;
        while (true) {
            int s = -1;
            for (int j = 0; j <= n; ++j) {
                if (phase == 2 && N[j] == -1) continue;
                if (s == -1 || D[x_row][j] < D[x_row][s] - EPS ||
                    (fabs(D[x_row][j] - D[x_row][s]) <= EPS && N[j] < N[s]))
                    s = j;
            }
            if (D[x_row][s] > -EPS) return true;
            int r = -1;
            // 在正系数行中取最小比值，保证换基后其他基本变量仍非负。
            for (int i = 0; i < m; ++i) {
                if (D[i][s] < EPS) continue;
                if (r == -1 || D[i][n + 1] / D[i][s] < D[r][n + 1] / D[r][s] - EPS ||
                    (fabs(D[i][n + 1] / D[i][s] - D[r][n + 1] / D[r][s]) <= EPS &&
                     B[i] < B[r]))
                    r = i;
            }
            if (r == -1) return false;
            pivot(r, s);
        }
    };
    int r = 0;
    for (int i = 1; i < m; ++i)
        if (D[i][n + 1] < D[r][n + 1]) r = i;
    // 初始右端有负数时，先用人工变量找可行基，再优化原目标。
    if (D[r][n + 1] < -EPS) {
        pivot(r, n);
        if (!solve(1) || D[m + 1][n + 1] < -EPS) return 0;
        for (int i = 0; i < m; ++i)
            if (B[i] == -1) {
                int s = -1;
                for (int j = 0; j <= n; ++j)
                    if (s == -1 || D[i][j] < D[i][s] - EPS) s = j;
                pivot(i, s);
            }
    }
    if (!solve(2)) return -1;
    fill_n(x, n, 0);
    for (int i = 0; i < m; ++i)
        if (B[i] < n) x[B[i]] = D[i][n + 1];
    ans = D[m][n + 1];
    return 1;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
