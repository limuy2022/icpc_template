#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
int kuhn_match[GN], kuhn_vis[GN], kuhn_tim;
bool kuhn_dfs(const Graph& g, int u) {
    for (int id = g.head[u]; id; id = g.line[id].next) {
        int v = g.line[id].v;
        if (kuhn_vis[v] == kuhn_tim) continue;
        kuhn_vis[v] = kuhn_tim;
        if (!kuhn_match[v] || kuhn_dfs(g, kuhn_match[v])) {
            kuhn_match[v] = u;
            return true;
        }
    }
    return false;
}
int kuhn(const Graph& g, int R) {
    fill_n(kuhn_match + 1, R, 0);
    int ans = 0;
    for (int u = 1; u <= g.n; ++u) {
        ++kuhn_tim;
        if (kuhn_dfs(g, u)) ++ans;
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
