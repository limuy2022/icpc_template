#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 返回静态表，下次调用覆盖。滚动维护组合数第 n-1 行。
const ll* connected_labeled_graphs(int N, ll mod) {
    constexpr int CONN_N = 10005;
    static ll choose[CONN_N], all[CONN_N], conn[CONN_N];
    fill_n(choose, N + 1, 0);
    choose[0] = 1 % mod;
    for (int n = 0; n <= N; ++n) all[n] = pow_mod(2, (u64)n * (n ? n - 1 : 0) / 2, mod);
    for (int n = 1; n <= N; ++n) {
        conn[n] = all[n];
        // 按 1 号点所在连通块的大小分类扣除，剩余顶点可任意连边。
        for (int k = 1; k < n; ++k) {
            ll term = mul_mod(choose[k - 1], conn[k], mod);
            term = mul_mod(term, all[n - k], mod);
            conn[n] = norm((i128)conn[n] - term, mod);
        }
        for (int j = n; j >= 1; --j)
            choose[j] = norm((i128)choose[j] + choose[j - 1], mod);
    }
    return conn;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
