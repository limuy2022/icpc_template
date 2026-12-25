#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
namespace KM {
constexpr int KM_CAP = 505;
ll w[KM_CAP][KM_CAP]; // 1-based 最小权矩阵（求最大权取负）
int assignment[KM_CAP];
void init(int n, int m, ll def = 1LL << 50) {
    for (int i = 1; i <= n; ++i) fill_n(w[i] + 1, m, def);
}
ll hungarian(int n, int m) { // 要求 n <= m
    ll INF = LLONG_MAX;
    static ll u[KM_CAP], v[KM_CAP], best[KM_CAP];
    static int p[KM_CAP], way[KM_CAP];
    static char used[KM_CAP];
    fill_n(u, n + 1, 0);
    fill_n(v, m + 1, 0);
    fill_n(p, m + 1, 0);
    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;
        fill_n(best, m + 1, INF);
        fill_n(way, m + 1, 0);
        fill_n(used, m + 1, 0);
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            ll delta = INF;
            // best[j] 记录交替树到未访问列 j 的最小松弛量。
            for (int j = 1; j <= m; ++j)
                if (!used[j]) {
                    ll cur = w[i0][j] - u[i0] - v[j];
                    if (cur < best[j]) best[j] = cur, way[j] = j0;
                    if (best[j] < delta) delta = best[j], j1 = j;
                }
            // 按最小松弛量调整势，保持已有紧边并产生新的紧边。
            for (int j = 0; j <= m; ++j)
                if (used[j])
                    u[p[j]] += delta, v[j] -= delta;
                else
                    best[j] -= delta;
            j0 = j1;
        } while (p[j0]);
        do {
            int pre = way[j0];
            p[j0] = p[pre];
            j0 = pre;
        } while (j0);
    }
    for (int j = 1; j <= m; ++j)
        if (p[j]) assignment[p[j]] = j;
    return -v[0];
}
} // namespace KM
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
