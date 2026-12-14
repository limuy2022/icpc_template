#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace CUT {
int timer, top;
int tin[GN], low[GN], stamp[GN];
char cut[GN], bridge[GA / 2 + 1];
int edge_stack[GA / 2 + 1];
// 圆方森林总关联数小于 2n。第 i 块存于 ver[off[i]..off[i+1])。
int ver[2 * GN], off[GN + 1], bc;
int add(Graph& g, int u, int v) {
    if (u == v) return -1;
    return (g.add_undirected(u, v) + 1) / 2;
}
void dfs(const Graph& g, int u, int parent_edge) {
    tin[u] = low[u] = ++timer;
    int children = 0;
    for (int arc = g.head[u]; arc; arc = g.line[arc].next) {
        int v = g.line[arc].v, id = (arc + 1) / 2;
        // 只跳过来时的边号，平行边仍能作为返祖边降低 low。
        if (id == parent_edge) continue;
        if (!tin[v]) {
            ++children;
            edge_stack[top++] = id;
            dfs(g, v, id);
            low[u] = min(low[u], low[v]);
            // 等号时能回到 u，树边不是桥，但仍要分出一个点双分量。
            if (low[v] > tin[u]) bridge[id] = true;
            if (low[v] >= tin[u]) {
                if (parent_edge != -1) cut[u] = true;
                int block_id = bc++;
                off[bc] = off[block_id];
                while (true) {
                    int e = edge_stack[--top];
                    int a = g.line[2 * e].v, b = g.line[2 * e - 1].v;
                    for (int x : {a, b})
                        if (stamp[x] != block_id) {
                            stamp[x] = block_id;
                            ver[off[bc]++] = x;
                        }
                    if (e == id) break;
                }
            }
        } else if (tin[v] < tin[u]) {
            low[u] = min(low[u], tin[v]);
            edge_stack[top++] = id;
        }
    }
    // DFS 根没有父方向，至少有两棵 DFS 子树才是割点。
    if (parent_edge == -1) cut[u] = children > 1;
}
void build_cuts(const Graph& g) {
    int n = g.n;
    timer = top = 0;
    bc = off[0] = 0;
    fill_n(tin + 1, n, 0);
    fill_n(low + 1, n, 0);
    fill_n(stamp + 1, n, -1);
    fill_n(cut + 1, n, 0);
    fill_n(bridge + 1, g.cnt / 2, 0);
    for (int u = 1; u <= n; ++u)
        if (!tin[u]) {
            if (!g.head[u]) {
                ver[off[bc]] = u;
                off[bc + 1] = off[bc] + 1;
                ++bc;
            }
            dfs(g, u, -1);
        }
}
} // namespace CUT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
