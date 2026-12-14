#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// 三维计算几何基础 + 增量三维凸包（O(n^2)，返回所有外法向逆时针三角面）
struct P3 {
    ld x, y, z;
    P3 operator+(P3 p) const { return {x + p.x, y + p.y, z + p.z}; }
    P3 operator-(P3 p) const { return {x - p.x, y - p.y, z - p.z}; }
    P3 operator*(ld k) const { return {x * k, y * k, z * k}; }
};
ld dot3(P3 a, P3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
P3 cross3(P3 a, P3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
ld len3(P3 a) {
    return sqrtl(max(0.0L, dot3(a, a)));
}
ld dist_point_plane(P3 p, P3 a, P3 b, P3 c) {
    P3 n = cross3(b - a, c - a);
    return fabsl(dot3(p - a, n)) / len3(n);
}
// 增量三维凸包：默认做微小随机扰动防共面退化，返回三角面顶点下标 {a, b, c}
vector<array<int, 3>> convex_hull_3d(vector<P3> p) {
    int n = (int)p.size();
    if (n < 4) return {};
    static mt19937 rng(random_device{}());
    uniform_real_distribution<ld> dist(-5e-10L, 5e-10L);
    for (auto& pt : p) pt.x += dist(rng), pt.y += dist(rng), pt.z += dist(rng);
    auto vol6 = [&](const array<int, 3>& f, P3 q) {
        return dot3(cross3(p[f[1]] - p[f[0]], p[f[2]] - p[f[0]]), q - p[f[0]]);
    };
    vector<array<int, 3>> faces = {{0, 1, 2}, {0, 2, 1}};
    constexpr int HULL3_N = 2005;
    static bool vis[HULL3_N][HULL3_N]; // 每轮覆盖当前所有面的有向边
    for (int i = 3; i < n; ++i) {
        vector<array<int, 3>> nxt;
        // 法向朝外，点在面外侧时删面，记录每条有向边所属面的可见性。
        for (auto& f : faces) {
            bool see = sgn(vol6(f, p[i])) > 0;
            if (!see) nxt.push_back(f);
            for (int k = 0; k < 3; ++k) vis[f[k]][f[(k + 1) % 3]] = see;
        }
        // 一侧可见、一侧不可见的边组成轮廓，逐边与新点连成面。
        for (auto& f : faces)
            for (int k = 0; k < 3; ++k) {
                int u = f[k], v = f[(k + 1) % 3];
                if (vis[u][v] && !vis[v][u]) nxt.push_back({u, v, i});
            }
        faces.swap(nxt);
    }
    return faces;
}
pair<ld, ld> hull3d_area_vol(const vector<P3>& p, const vector<array<int, 3>>& faces) {
    ld area = 0, vol = 0;
    for (auto [a, b, c] : faces) {
        P3 cr = cross3(p[b] - p[a], p[c] - p[a]);
        area += 0.5L * len3(cr), vol += dot3(p[a], cr) / 6.0L;
    }
    return {area, fabsl(vol)};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
