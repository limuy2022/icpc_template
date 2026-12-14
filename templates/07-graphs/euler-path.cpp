#include <bits/stdc++.h>
using namespace std;
// Hierholzer 当前弧求欧拉路径/回路（1-based，无解返回空；directed=true 有向，false 无向）
vector<int> euler_path(int n, const vector<pair<int, int>>& edges, bool directed) {
    int m = (int)edges.size();
    if (!m) return {1};
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> in(n + 1), out(n + 1), deg(n + 1);
    for (int i = 0; i < m; ++i) {
        auto [u, v] = edges[i];
        adj[u].push_back({v, i});
        if (directed)
            ++out[u], ++in[v];
        else
            adj[v].push_back({u, i}), ++deg[u], ++deg[v];
    }
    int start = -1, s_cnt = 0, t_cnt = 0, odd = 0;
    for (int i = 1; i <= n; ++i) {
        if (directed) {
            if (out[i] - in[i] == 1)
                start = i, ++s_cnt;
            else if (in[i] - out[i] == 1)
                ++t_cnt;
            else if (in[i] != out[i])
                return {};
            if (start == -1 && out[i]) start = i;
        } else {
            if (deg[i] & 1) start = i, ++odd;
            if (start == -1 && deg[i]) start = i;
        }
    }
    if (directed ? !(s_cnt == t_cnt && s_cnt <= 1) : !(odd == 0 || odd == 2)) return {};
    vector<int> cur(n + 1), stk = {start}, path;
    vector<char> used(m);
    // 走到无边可用才把顶点记入答案，回溯顺序与路径方向相反。
    while (!stk.empty()) {
        int u = stk.back();
        while (cur[u] < (int)adj[u].size() && used[adj[u][cur[u]].second]) ++cur[u];
        if (cur[u] < (int)adj[u].size()) {
            auto [v, id] = adj[u][cur[u]++];
            used[id] = 1;
            stk.push_back(v);
        } else {
            path.push_back(u);
            stk.pop_back();
        }
    }
    if ((int)path.size() != m + 1) return {}; // 排除不连通
    reverse(path.begin(), path.end());
    return path;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
