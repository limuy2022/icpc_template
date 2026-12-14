#include <bits/stdc++.h>
using namespace std;
// 1) Kruskal 最小生成树（1-based），不连通返回 -1
long long mst_kruskal(int n, vector<array<long long, 3>> edges) {
    sort(edges.begin(), edges.end(), [](auto& a, auto& b) { return a[2] < b[2]; });
    vector<int> fa(n + 1);
    iota(fa.begin(), fa.end(), 0);
    function<int(int)> find = [&](int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    };
    long long sum = 0;
    int cnt = 0;
    for (auto [u, v, w] : edges) {
        int ru = find((int)u), rv = find((int)v);
        if (ru != rv) fa[ru] = rv, sum += w, ++cnt;
    }
    return cnt == n - 1 ? sum : -1;
}
// 2) 拓扑排序（Kahn，1-based），有环返回空
vector<int> topo_sort(int n, const vector<vector<int>>& g) {
    vector<int> deg(n + 1), ord;
    for (int u = 1; u <= n; ++u)
        for (int v : g[u]) ++deg[v];
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (!deg[i]) q.push(i);
    // 每删一个零入度点就释放它的出边，出队不足 n 次说明有环。
    while (!q.empty()) {
        int u = q.front();
        q.pop(), ord.push_back(u);
        for (int v : g[u])
            if (--deg[v] == 0) q.push(v);
    }
    return (int)ord.size() == n ? ord : vector<int>{};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
