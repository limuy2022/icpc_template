#include <bits/stdc++.h>
using namespace std;
// Stoer-Wagner 无向带权图全局最小割，O(V^3)，1-based 邻接矩阵 g[1..n][1..n]
constexpr int SW_N = 1005;
long long stoer_wagner(int n, long long g[][SW_N]) {
    static int v[SW_N];
    static long long w[SW_N];
    static bool vis[SW_N];
    iota(v, v + n, 1);
    long long best = LLONG_MAX;
    for (int m = n; m > 1; --m) {
        fill_n(w, m, 0), fill_n(vis, m, false);
        int prev_i = 0;
        for (int step = 0; step < m; ++step) {
            int sel = -1;
            for (int i = 0; i < m; ++i)
                if (!vis[i] && (sel == -1 || w[i] > w[sel])) sel = i;
            vis[sel] = true;
            // 最后加入点的连接权即本轮割值，记录后与倒数第二点合并。
            if (step == m - 1) {
                best = min(best, w[sel]);
                for (int i = 0; i < m; ++i)
                    if (i != prev_i && i != sel) {
                        g[v[prev_i]][v[i]] += g[v[sel]][v[i]];
                        g[v[i]][v[prev_i]] = g[v[prev_i]][v[i]];
                    }
                v[sel] = v[m - 1];
            } else {
                prev_i = sel;
                for (int i = 0; i < m; ++i)
                    if (!vis[i]) w[i] += g[v[sel]][v[i]];
            }
        }
    }
    return best == LLONG_MAX ? 0 : best;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
