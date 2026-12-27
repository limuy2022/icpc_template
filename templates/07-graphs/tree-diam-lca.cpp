#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 1) 树的直径（树形 DP，支持负边权，返回 {直径长度, {端点 u, v}}，1-based）
constexpr int ELCA_N = 200005, ELCA_LG = __lg(2 * ELCA_N) + 1;
using TreeGraph = ForwardStar<long long, ELCA_N, 2 * ELCA_N>;
pair<long long, pair<int, int>> tree_diameter(const TreeGraph& g) {
    if (g.n <= 0) return {0, {0, 0}};
    // 初值 0 允许单点空路径；若要求至少一条边，把 best 初值改为 LLONG_MIN。
    long long best = 0;
    int bu = 1, bv = 1;
    static long long down[ELCA_N];
    static int far[ELCA_N];
    auto dfs = [&](auto&& self, int u, int p) -> void {
        down[u] = 0, far[u] = u;
        for (int i = g.head[u]; i; i = g.line[i].next) {
            auto [v, nxt, w] = g.line[i];
            if (v == p) continue;
            self(self, v, u);
            // 拼合当前子树最优链与来自 v 的链，自然兼容负边权。
            if (down[u] + w + down[v] > best) {
                best = down[u] + w + down[v];
                bu = far[u], bv = far[v];
            }
            if (w + down[v] > down[u]) down[u] = w + down[v], far[u] = far[v];
        }
    };
    dfs(dfs, 1, 0);
    return {best, {bu, bv}};
}
// 2) 欧拉序 RMQ O(1) LCA（1-based，无权树）
namespace ELCA {

int st[ELCA_LG][ELCA_N * 2], pos[ELCA_N], dep[ELCA_N], tot;
int better(int a, int b) {
    return dep[a] < dep[b] ? a : b;
}
void dfs(int u, int p, const TreeGraph& g) {
    // 每次从子节点返回都再记父节点，两点首次出现间的最浅点即 LCA。
    pos[u] = ++tot, st[0][tot] = u;
    for (int i = g.head[u]; i; i = g.line[i].next) {
        int v = g.line[i].v;
        if (v != p) {
            dep[v] = dep[u] + 1, dfs(v, u, g);
            st[0][++tot] = u;
        }
    }
}
void build(const TreeGraph& g, int rt = 1) {
    tot = 0, dep[rt] = 0, dfs(rt, 0, g);
    for (int k = 1; (1 << k) <= tot; ++k)
        for (int i = 1; i + (1 << k) - 1 <= tot; ++i)
            st[k][i] = better(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
}
int query(int u, int v) {
    int l = pos[u], r = pos[v];
    if (l > r) swap(l, r);
    int k = 31 - __builtin_clz(r - l + 1);
    return better(st[k][l], st[k][r - (1 << k) + 1]);
}
} // namespace ELCA
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
