#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 最小割树（Gomory-Hu Tree）：O(V) 次最大流求无向图任意两点最小割，1-based
// 输入边集 {u, v, w}，返回最小割树的 n-1 条边 {u, v, cut}
vector<array<long long, 3>> gomory_hu(int n, const vector<array<long long, 3>>& edges) {
    static ForwardStar<long long> g;
    static int dep[GN], cur[GN], p[GN];
    fill_n(p + 1, n, 1);
    vector<array<long long, 3>> tree;
    // 每次重建无向残量网络，弧从 2 编号，反向弧为 i^1。
    auto reset = [&]() {
        g.init(n), g.cnt = 1;
        for (auto [u, v, w] : edges) g.add_undirected(u, v, w);
    };
    auto bfs = [&](int s, int t) {
        fill_n(dep + 1, n, -1);
        queue<int> q;
        dep[s] = 0, q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = g.head[u]; i; i = g.line[i].next) {
                auto& e = g.line[i];
                if (e.val > 0 && dep[e.v] == -1) dep[e.v] = dep[u] + 1, q.push(e.v);
            }
        }
        return dep[t] != -1;
    };
    function<long long(int, int, long long)> dfs = [&](int u, int t, long long f) {
        if (u == t || !f) return f;
        long long ret = 0;
        for (int& i = cur[u]; i; i = g.line[i].next) {
            auto& e = g.line[i];
            if (dep[e.v] == dep[u] + 1 && e.val > 0) {
                long long d = dfs(e.v, t, min(f, e.val));
                if (d) {
                    e.val -= d, g.line[i ^ 1].val += d, ret += d, f -= d;
                    if (!f) break;
                }
            }
        }
        return ret;
    };
    for (int s = 2; s <= n; ++s) {
        int t = p[s];
        reset();
        long long flow = 0;
        while (bfs(s, t)) copy_n(g.head + 1, n, cur + 1), flow += dfs(s, t, 1LL << 60);
        tree.push_back({s, t, flow});
        // 最后一次 BFS 标出残量图源侧，同侧且同父的待处理点改挂到 s。
        for (int i = s + 1; i <= n; ++i)
            if (dep[i] != -1 && p[i] == t) p[i] = s;
    }
    return tree;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
