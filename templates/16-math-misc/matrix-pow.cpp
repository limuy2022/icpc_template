#include <bits/stdc++.h>
using namespace std;
// 矩阵快速幂（模 p < 2^31；广义 min-plus 矩阵乘只需把 + 改 min、* 改 +、单位阵对角 0 其余 INF）
using Mat = vector<vector<long long>>;
Mat mat_mul(const Mat& a, const Mat& b, long long mod) {
    int n = (int)a.size(), m = (int)b[0].size(), k = (int)b.size();
    Mat c(n, vector<long long>(m));
    for (int i = 0; i < n; ++i)
        for (int t = 0; t < k; ++t)
            if (a[i][t])
                for (int j = 0; j < m; ++j)
                    c[i][j] = (c[i][j] + a[i][t] * b[t][j]) % mod;
    return c;
}
Mat mat_pow(Mat a, long long e, long long mod) {
    int n = (int)a.size();
    Mat r(n, vector<long long>(n));
    // 单位矩阵对应零次幂，按指数的二进制位累乘选中的幂。
    for (int i = 0; i < n; ++i) r[i][i] = 1 % mod;
    for (; e; e >>= 1, a = mat_mul(a, a, mod))
        if (e & 1) r = mat_mul(r, a, mod);
    return r;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
