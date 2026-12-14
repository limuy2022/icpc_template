#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// LGV 引理：DAG 上从起点 A[0..k-1] 到终点 B[0..k-1] 的两两不相交路径方案数（模素数 p）
long long lgv_paths(int n, const vector<vector<int>>& dag, const vector<int>& A,
                    const vector<int>& B, long long p) {
    int k = (int)A.size();
    vector<int> deg(n + 1), ord;
    for (int u = 1; u <= n; ++u)
        for (int v : dag[u]) ++deg[v];
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (!deg[i]) q.push(i);
    while (!q.empty()) {
        int u = q.front();
        q.pop(), ord.push_back(u);
        for (int v : dag[u])
            if (--deg[v] == 0) q.push(v);
    }
    vector<vector<long long>> mat(k, vector<long long>(k));
    // 每个起点做一次拓扑 DP，得到起点到各终点的路径数矩阵。
    for (int i = 0; i < k; ++i) {
        vector<long long> dp(n + 1);
        dp[A[i]] = 1;
        for (int u : ord)
            if (dp[u])
                for (int v : dag[u]) dp[v] = (dp[v] + dp[u]) % p;
        for (int j = 0; j < k; ++j) mat[i][j] = dp[B[j]];
    }
    long long det = 1;
    // 行列式按排列带符号计数；只有排除其他配对后才能直接当方案数。
    for (int i = 0; i < k; ++i) {
        int piv = i;
        while (piv < k && !mat[piv][i]) ++piv;
        if (piv == k) return 0;
        if (piv != i) swap(mat[piv], mat[i]), det = (p - det) % p;
        det = mul_mod(det, mat[i][i], p);
        long long inv = pow_mod(mat[i][i], p - 2, p);
        for (int r = i + 1; r < k; ++r) {
            if (!mat[r][i]) continue;
            long long f = mul_mod(mat[r][i], inv, p);
            for (int c = i; c < k; ++c)
                mat[r][c] = (mat[r][c] - mul_mod(f, mat[i][c], p) + p) % p;
        }
    }
    return det;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
