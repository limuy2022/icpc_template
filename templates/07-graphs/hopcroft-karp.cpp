#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace HK {
int shortest;
int HK_INF = INT_MAX / 4;
int left_match[GN], right_match[GN], dist[GN], cur[GN];
bool bfs(const Graph& g) {
    int L = g.n;
    queue<int> q;
    shortest = HK_INF;
    // 从所有未匹配左点同时出发，只为本轮最短增广路分层。
    for (int u = 1; u <= L; ++u) {
        dist[u] = left_match[u] == -1 ? 0 : HK_INF;
        if (dist[u] == 0) q.push(u);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (dist[u] >= shortest) continue;
        for (int id = g.head[u]; id; id = g.line[id].next) {
            int v = g.line[id].v;
            int mate = right_match[v];
            if (mate == -1)
                shortest = dist[u] + 1;
            else if (dist[mate] == HK_INF) {
                dist[mate] = dist[u] + 1;
                q.push(mate);
            }
        }
    }
    return shortest != HK_INF;
}
bool dfs(const Graph& g, int u) {
    // 当前弧在本轮共用，沿层次递增的交替路寻找空闲右点。
    for (int& id = cur[u]; id; id = g.line[id].next) {
        int v = g.line[id].v, mate = right_match[v];
        bool good = mate == -1 ? dist[u] + 1 == shortest
                               : dist[mate] == dist[u] + 1 && dfs(g, mate);
        if (good) {
            left_match[u] = v;
            right_match[v] = u;
            return true;
        }
    }
    dist[u] = HK_INF;
    return false;
}
int hopcroft_karp(const Graph& g, int R) {
    int L = g.n;
    fill_n(left_match + 1, L, -1);
    fill_n(right_match + 1, R, -1);
    int answer = 0;
    while (bfs(g)) {
        copy_n(g.head + 1, L, cur + 1);
        for (int u = 1; u <= L; ++u)
            if (left_match[u] == -1 && dfs(g, u)) ++answer;
    }
    return answer;
}
} // namespace HK
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
