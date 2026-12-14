#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 辗转相除求行列式，同时支持质数与合数模数 p
constexpr int MT_N = 505;
ll determinant_mod(ll a[][MT_N], int n, ll p) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) a[i][j] = norm(a[i][j], p);
    ll ans = 1 % p;
    for (int col = 0; col < n; ++col) {
        for (int i = col + 1; i < n; ++i) {
            // 用辗转相除消元，无需模逆；每次交换两行都要翻转符号。
            while (a[i][col]) {
                ll t = a[col][col] / a[i][col];
                if (t) {
                    for (int j = col; j < n; ++j)
                        a[col][j] = (a[col][j] - (i128)t * a[i][j] % p + p) % p;
                }
                swap_ranges(a[col] + col, a[col] + n, a[i] + col);
                ans = ans ? p - ans : 0;
            }
        }
        ans = (i128)ans * a[col][col] % p;
        if (!ans) return 0;
    }
    return ans;
}
ll spanning_tree_count(const ForwardStar<ll>& g, ll p) {
    int n = g.n;
    if (n == 0) return 0;
    int k = n - 1;
    static ll a[MT_N][MT_N];
    for (int i = 0; i < k; i++) fill_n(a[i], k, 0);
    // 删除第 n 行列，但连向 n 的边仍计入保留顶点的度数。
    for (int u = 1; u <= k; ++u) {
        for (int id = g.head[u]; id; id = g.line[id].next) {
            int v = g.line[id].v;
            ll w = g.line[id].val;
            if (u == v) continue;
            a[u - 1][u - 1] = norm((i128)a[u - 1][u - 1] + w, p);
            if (v <= k) a[u - 1][v - 1] = norm((i128)a[u - 1][v - 1] - w, p);
        }
    }
    return determinant_mod(a, k, p);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
