#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace BFS01 {
int dis[GN];
char vis[GN];
// 点号 1..n，源点放在 src[1..k]，边权只能是 0 或 1。
void bfs01(const Graph& g, const int src[], int k) {
    fill_n(dis + 1, g.n, INT_MAX);
    fill_n(vis + 1, g.n, 0);
    deque<int> q;
    for (int i = 1; i <= k; ++i) dis[src[i]] = 0, q.push_back(src[i]);
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = g.head[u]; i; i = g.line[i].next) {
            int v = g.line[i].v, w = g.line[i].val;
            if (dis[v] <= dis[u] + w) continue;
            dis[v] = dis[u] + w;
            // 零权仍在当前层，单位权进下一层，首次弹出时距离最优。
            if (w)
                q.push_back(v);
            else
                q.push_front(v);
        }
    }
}
} // namespace BFS01
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
