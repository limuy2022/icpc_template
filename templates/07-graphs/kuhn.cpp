#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace KUHN {
int match[GN], vis[GN], tim;
bool dfs(const Graph& g, int u) {
    for (int id = g.head[u]; id; id = g.line[id].next) {
        int v = g.line[id].v;
        if (vis[v] == tim) continue;
        vis[v] = tim;
        // 右点已匹配时，递归尝试给原来的左点另找去处。
        if (!match[v] || dfs(g, match[v])) {
            match[v] = u;
            return true;
        }
    }
    return false;
}
int kuhn(const Graph& g, int R) {
    fill_n(match + 1, R, 0);
    int ans = 0;
    for (int u = 1; u <= g.n; ++u) {
        ++tim;
        if (dfs(g, u)) ++ans;
    }
    return ans;
}
} // namespace KUHN
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
