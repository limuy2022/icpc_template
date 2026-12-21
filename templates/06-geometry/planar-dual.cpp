#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// 平面图转对偶图（极角排序拆半边，追踪所有闭合面，1-based 顶点）
namespace PlanarDual {
constexpr int DUAL_N = 100005, DUAL_M = DUAL_N * 3;
Point p[DUAL_N];
int to[DUAL_M * 2], nxt[DUAL_M * 2], face[DUAL_M * 2];
vector<int> out[DUAL_N];
ld area2[DUAL_M]; // 各面有向两倍面积（内面 > 0，树/桥为 0，各连通块外环 < 0）
int ecnt, fcnt;
void init(int n) {
    for (int i = 1; i <= n; ++i) out[i].clear();
    ecnt = fcnt = 0;
}
void add_edge(int u, int v) {
    to[ecnt] = v, out[u].push_back(ecnt++);
    to[ecnt] = u, out[v].push_back(ecnt++);
}
void build(int n) {
    for (int u = 1; u <= n; ++u) {
        auto& g = out[u];
        sort(g.begin(), g.end(),
             [&](int a, int b) { return polar_cmp(p[to[a]] - p[u], p[to[b]] - p[u]); });
        int d = (int)g.size();
        // 沿反边入点 u 后取极角前驱出边，保证每个有界内面按逆时针围出。
        for (int i = 0; i < d; ++i) nxt[g[i] ^ 1] = g[(i - 1 + d) % d];
    }
    fill_n(face, ecnt, -1);
    for (int e = 0; e < ecnt; ++e) {
        if (face[e] != -1) continue;
        ld s = 0;
        for (int cur = e; face[cur] == -1; cur = nxt[cur]) {
            face[cur] = fcnt;
            s += cross(p[to[cur ^ 1]], p[to[cur]]);
        }
        area2[fcnt++] = s;
    }
}
} // namespace PlanarDual
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
