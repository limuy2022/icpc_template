#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// LGV 引理：DAG 上从起点 A[0..k-1] 到终点 B[0..k-1] 的两两不相交路径方案数（模素数 p）
constexpr int LGV_K = 505;
ll lgv_paths(const Graph& dag, const int A[], const int B[], int k, ll p) {
    static int deg[GN], ord[GN];
    static ll dp[GN], mat[LGV_K][LGV_K];
    // Kahn 拓扑排序；出队不足 n 个说明存在环，返回 -1。
    fill_n(deg + 1, dag.n, 0);
    for (int i = 1; i <= dag.cnt; ++i) ++deg[dag.line[i].v];
    int r = 0;
    for (int i = 1; i <= dag.n; ++i)
        if (!deg[i]) ord[++r] = i;
    for (int l = 1; l <= r; ++l)
        for (int e = dag.head[ord[l]]; e; e = dag.line[e].next)
            if (!--deg[dag.line[e].v]) ord[++r] = dag.line[e].v;
    if (r != dag.n) return -1;
    // 每个起点跑一遍拓扑 DP，填入路径计数矩阵的一行。
    for (int i = 0; i < k; ++i) {
        fill_n(dp + 1, dag.n, 0);
        dp[A[i]] = 1 % p;
        for (int j = 1; j <= dag.n; ++j) {
            int u = ord[j];
            for (int e = dag.head[u]; e; e = dag.line[e].next) {
                int v = dag.line[e].v;
                dp[v] = norm((i128)dp[v] + dp[u], p);
            }
        }
        for (int j = 0; j < k; ++j) mat[i][j] = dp[B[j]];
    }
    long long det = 1 % p;
    // 行列式按排列带符号计数；只有排除其他配对后才能直接当方案数。
    for (int i = 0; i < k; ++i) {
        int piv = i;
        while (piv < k && !mat[piv][i]) ++piv;
        if (piv == k) return 0;
        if (piv != i) swap_ranges(mat[piv], mat[piv] + k, mat[i]), det = (p - det) % p;
        det = mul_mod(det, mat[i][i], p);
        long long inv = pow_mod(mat[i][i], p - 2, p);
        for (int r = i + 1; r < k; ++r) {
            if (!mat[r][i]) continue;
            long long f = mul_mod(mat[r][i], inv, p);
            for (int c = i; c < k; ++c)
                mat[r][c] = norm((i128)mat[r][c] - mul_mod(f, mat[i][c], p), p);
        }
    }
    return det;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
