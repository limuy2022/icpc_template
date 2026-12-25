#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// Hierholzer 当前弧求欧拉路径/回路（1-based，无解返回 false；directed=true 有向，false 无向）
bool euler_path(int n, const pair<int, int> edges[], int m, bool directed, int path[]) {
    if (!m) return n > 0 ? (path[0] = 1, true) : false;
    static Graph g;
    static int in[GN], out[GN], deg[GN], stk[GA + 1];
    static bool used[GA];
    g.init(n);
    fill_n(in + 1, n, 0), fill_n(out + 1, n, 0), fill_n(deg + 1, n, 0);
    fill_n(used, m, false);
    for (int i = 0; i < m; i++) {
        auto [u, v] = edges[i];
        if (directed)
            g.add(u, v, i), ++out[u], ++in[v];
        else
            g.add_undirected(u, v, i), ++deg[u], ++deg[v];
    }
    int start = -1, s_cnt = 0, t_cnt = 0, odd = 0;
    for (int i = 1; i <= n; ++i) {
        if (directed) {
            if (out[i] - in[i] == 1)
                start = i, ++s_cnt;
            else if (in[i] - out[i] == 1)
                ++t_cnt;
            else if (in[i] != out[i])
                return false;
            if (start == -1 && out[i]) start = i;
        } else {
            if (deg[i] & 1) start = i, ++odd;
            if (start == -1 && deg[i]) start = i;
        }
    }
    if (directed ? !(s_cnt == t_cnt && s_cnt <= 1) : !(odd == 0 || odd == 2))
        return false;
    int top = 0, pos = m;
    stk[++top] = start;
    // 直接推进临时图的表头，成对的无向弧共用输入边号。
    while (top) {
        int u = stk[top], &i = g.head[u];
        while (i && used[g.line[i].val]) i = g.line[i].next;
        if (!i)
            path[pos--] = u, --top;
        else {
            used[g.line[i].val] = true;
            stk[++top] = g.line[i].v;
            i = g.line[i].next;
        }
    }
    return pos == -1; // 倒序回填，边未走完说明图不连通
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
