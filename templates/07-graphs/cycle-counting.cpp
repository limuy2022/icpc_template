#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 无向简单图双向建边。返回 {三元环数,四元环数}，时间 O(m sqrt m)。
pair<long long, long long> count_cycles(const Graph& g) {
    static int deg[GN], vis[GN], cnt[GN], stamp[GN];
    int n = g.n;
    fill_n(vis + 1, n, 0), fill_n(stamp + 1, n, 0), fill_n(deg + 1, n, 0);
    for (int i = 1; i <= g.cnt; i++) ++deg[g.line[i].v];
    auto lt = [](int u, int v) { return deg[u] != deg[v] ? deg[u] < deg[v] : u < v; };
    long long c3 = 0, c4 = 0;
    // 固定序最大的 u，沿 u-v-w 枚举，按 w 合并两条二步路径。
    for (int u = 1; u <= n; u++) {
        for (int i = g.head[u]; i; i = g.line[i].next) vis[g.line[i].v] = u;
        for (int i = g.head[u]; i; i = g.line[i].next) {
            int v = g.line[i].v;
            if (!lt(v, u)) continue;
            for (int j = g.head[v]; j; j = g.line[j].next) {
                int w = g.line[j].v;
                if (!lt(w, u)) continue;
                if (vis[w] == u && lt(w, v)) ++c3;
                if (stamp[w] != u) stamp[w] = u, cnt[w] = 0;
                c4 += cnt[w]++;
            }
        }
    }
    return {c3, c4};
}
constexpr int CYCLE_N = 505;
constexpr long long CYCLE_INF = 1LL << 60;
// 3) 无向正权图最小环（Floyd，O(n^3)，1-based，无环返回 inf）
long long min_cycle_floyd(int n, const long long w[][CYCLE_N],
                          long long inf = CYCLE_INF) {
    static long long d[CYCLE_N][CYCLE_N];
    for (int i = 1; i <= n; i++) copy_n(w[i] + 1, n, d[i] + 1);
    long long ans = inf;
    for (int k = 1; k <= n; ++k) {
        // 先枚举以 k 为最大编号点的环，再允许最短路经过 k。
        for (int i = 1; i < k; ++i)
            for (int j = i + 1; j < k; ++j)
                if (d[i][j] < inf && w[i][k] < inf && w[k][j] < inf) {
                    __int128_t s = (__int128_t)d[i][j] + w[i][k] + w[k][j];
                    if (s < ans) ans = (long long)s;
                }
        for (int i = 1; i <= n; ++i)
            if (d[i][k] < inf)
                for (int j = 1; j <= n; ++j)
                    if (d[k][j] < inf && (__int128_t)d[i][k] + d[k][j] < d[i][j])
                        d[i][j] = d[i][k] + d[k][j];
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
