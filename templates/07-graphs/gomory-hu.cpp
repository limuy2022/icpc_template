#include <bits/stdc++.h>
using namespace std;
// 最小割树（Gomory-Hu Tree）：O(V) 次最大流求无向图任意两点最小割，1-based
// 输入边集 {u, v, w}，返回最小割树的 n-1 条边 {u, v, cut}
vector<array<long long, 3>> gomory_hu(int n, const vector<array<long long, 3>>& edges) {
    struct E {
        int to, rev;
        long long cap;
    };
    vector<vector<E>> g(n + 1);
    auto add = [&](int u, int v, long long w) {
        g[u].push_back({v, (int)g[v].size(), w});
        g[v].push_back({u, (int)g[u].size() - 1, w});
    };
    for (auto [u, v, w] : edges) add((int)u, (int)v, w);
    vector<int> dep(n + 1), cur(n + 1), p(n + 1, 1);
    vector<array<long long, 3>> tree;
    auto reset = [&]() {
        for (int u = 1; u <= n; ++u) g[u].clear();
        for (auto [u, v, w] : edges) add((int)u, (int)v, w);
    };
    auto bfs = [&](int s, int t) {
        fill(dep.begin(), dep.end(), -1);
        queue<int> q;
        dep[s] = 0, q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto& e : g[u])
                if (e.cap > 0 && dep[e.to] == -1) dep[e.to] = dep[u] + 1, q.push(e.to);
        }
        return dep[t] != -1;
    };
    function<long long(int, int, long long)> dfs = [&](int u, int t, long long f) {
        if (u == t || !f) return f;
        long long ret = 0;
        for (int& i = cur[u]; i < (int)g[u].size(); ++i) {
            auto& e = g[u][i];
            if (dep[e.to] == dep[u] + 1 && e.cap > 0) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if (d) {
                    e.cap -= d, g[e.to][e.rev].cap += d, ret += d, f -= d;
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
        while (bfs(s, t)) fill(cur.begin(), cur.end(), 0), flow += dfs(s, t, 1LL << 60);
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
