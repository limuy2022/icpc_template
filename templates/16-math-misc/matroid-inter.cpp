#include <bits/stdc++.h>
using namespace std;
// 拟阵交（以彩色图最大彩虹森林为例：图拟阵 ∩ 划分拟阵，0-based 边下标）
// edges[i] = {u, v, color}（u, v in [0, n), color in [0, C)），返回选中的边下标集合
vector<int> matroid_inter_rainbow(int n, int C, const vector<array<int, 3>>& edges) {
    int m = (int)edges.size();
    vector<bool> in_S(m, false);
    auto build_dsu = [&](int skip, vector<int>& fa) {
        fa.resize(n), iota(fa.begin(), fa.end(), 0);
        function<int(int)> f = [&](int x) { return fa[x] == x ? x : fa[x] = f(fa[x]); };
        for (int i = 0; i < m; ++i)
            if (in_S[i] && i != skip) {
                int rx = f(edges[i][0]), ry = f(edges[i][1]);
                if (rx != ry) fa[rx] = ry;
            }
        return f;
    };
    while (true) {
        vector<int> col_cnt(C, 0), fa_all;
        for (int i = 0; i < m; ++i)
            if (in_S[i]) ++col_cnt[edges[i][2]];
        auto f_all = build_dsu(-1, fa_all);
        vector<int> pre(m, -1), dist(m, -1);
        queue<int> q;
        for (int y = 0; y < m; ++y)
            if (!in_S[y] && f_all(edges[y][0]) != f_all(edges[y][1]))
                dist[y] = 0, q.push(y);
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
                vector<int> fa_x;
                auto fx = build_dsu(u, fa_x);
                for (int y = 0; y < m; ++y)
                    if (!in_S[y] && dist[y] == -1 && fx(edges[y][0]) != fx(edges[y][1]))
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
