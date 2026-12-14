#include <bits/stdc++.h>
using namespace std;
// 拟阵交（以彩色图最大彩虹森林为例：图拟阵 ∩ 划分拟阵，0-based 边下标）
// edges[i] = {u, v, color}（u, v in [0, n), color in [0, C)），返回选中的边下标集合
vector<int> matroid_inter_rainbow(int n, int C, const vector<array<int, 3>>& edges) {
    int m = (int)edges.size();
    constexpr int MI_N = 200005;
    static bool in_S[MI_N];
    static int fa[MI_N], col_cnt[MI_N], pre[MI_N], dist[MI_N];
    fill_n(in_S, m, false);
    auto f = [](int x) {
        while (fa[x] != x) x = fa[x] = fa[fa[x]];
        return x;
    };
    auto build_dsu = [&](int skip) {
        iota(fa, fa + n, 0);
        for (int i = 0; i < m; ++i)
            if (in_S[i] && i != skip) {
                int rx = f(edges[i][0]), ry = f(edges[i][1]);
                if (rx != ry) fa[rx] = ry;
            }
    };
    while (true) {
        fill_n(col_cnt, C, 0);
        for (int i = 0; i < m; ++i)
            if (in_S[i]) ++col_cnt[edges[i][2]];
        build_dsu(-1);
        fill_n(pre, m, -1), fill_n(dist, m, -1);
        queue<int> q;
        for (int y = 0; y < m; ++y)
            if (!in_S[y] && f(edges[y][0]) != f(edges[y][1])) dist[y] = 0, q.push(y);
        int target = -1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (!in_S[u] && col_cnt[edges[u][2]] == 0) {
                target = u;
                break;
            }
            if (!in_S[u]) { // y -> x（划分拟阵：S - x + y 仍无同色）
                for (int x = 0; x < m; ++x)
                    if (in_S[x] && dist[x] == -1 && edges[x][2] == edges[u][2])
                        dist[x] = dist[u] + 1, pre[x] = u, q.push(x);
            } else { // x -> y（图拟阵：S - x + y 仍无环）
                build_dsu(u);
                for (int y = 0; y < m; ++y)
                    if (!in_S[y] && dist[y] == -1 && f(edges[y][0]) != f(edges[y][1]))
                        dist[y] = dist[u] + 1, pre[y] = u, q.push(y);
            }
        }
        if (target == -1) break;
        // 沿最短增广路翻转选中状态，加入的边比删掉的恰好多一条。
        for (int cur = target; cur != -1; cur = pre[cur]) in_S[cur] = !in_S[cur];
    }
    vector<int> res;
    for (int i = 0; i < m; ++i)
        if (in_S[i]) res.push_back(i);
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
