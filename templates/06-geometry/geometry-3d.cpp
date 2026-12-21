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
ld dist_point_plane(P3 p, P3 a, P3 b, P3 c) { // 需 a, b, c 不共线
    P3 n = cross3(b - a, c - a);
    return sgn(len3(n)) ? fabsl(dot3(p - a, n)) / len3(n) : 0;
}
// 增量三维凸包：归一化选初始四面体后再相对扰动，返回外法向三角面下标
vector<array<int, 3>> convex_hull_3d(const vector<P3>& p) {
    int n = (int)p.size();
    if (n < 4) return {};
    ld sc = 0;
    for (P3 v : p)
        sc = max({sc, fabsl(v.x - p[0].x), fabsl(v.y - p[0].y), fabsl(v.z - p[0].z)});
    if (sc == 0) return {};
    vector<P3> q(n);
    for (int i = 0; i < n; ++i) q[i] = (p[i] - p[0]) * (1.0L / sc);
    // q[0] 为原点，依次挑最远/最大面积/最大体积点建初始四面体，防共面破坏流形。
    auto pick = [&](auto f) {
        int id = -1;
        ld mx = EPS;
        for (int i = 1; i < n; ++i)
            if (ld v = f(i); v > mx) mx = v, id = i;
        return id;
    };
    int i1 = pick([&](int i) { return len3(q[i]); });
    int i2 = i1 < 0 ? -1 : pick([&](int i) { return len3(cross3(q[i1], q[i])); });
    P3 n0 = i2 < 0 ? P3{} : cross3(q[i1], q[i2]);
    int i3 = i2 < 0 ? -1 : pick([&](int i) { return fabsl(dot3(n0, q[i])); });
    if (i3 < 0) return {}; // 退化（共点/共线/共面，零体积）
    if (dot3(n0, q[i3]) > 0) swap(i1, i2);
    // 归一化后加相对扰动并直接判 > 0（不套 EPS）防共面破洞。
    static mt19937 rng(random_device{}());
    uniform_real_distribution<ld> dist(-1e-9L, 1e-9L);
    for (auto& pt : q) pt.x += dist(rng), pt.y += dist(rng), pt.z += dist(rng);
    vector<array<int, 3>> faces = {{0, i1, i2}, {0, i3, i1}, {i1, i3, i2}, {i2, i3, 0}},
                          nxt;
    constexpr int HULL3_N = 2005;
    static bool vis[HULL3_N][HULL3_N];
    for (int i = 1; i < n; ++i) {
        if (i == i1 || i == i2 || i == i3) continue;
        nxt.clear();
        for (auto& f : faces) {
            bool see =
                dot3(cross3(q[f[1]] - q[f[0]], q[f[2]] - q[f[0]]), q[i] - q[f[0]]) > 0;
            if (!see) nxt.push_back(f);
            for (int k = 0; k < 3; ++k) vis[f[k]][f[(k + 1) % 3]] = see;
        }
        for (auto& f : faces)
            for (int k = 0; k < 3; ++k)
                if (int u = f[k], v = f[(k + 1) % 3]; vis[u][v] && !vis[v][u])
                    nxt.push_back({u, v, i});
        faces.swap(nxt);
    }
    return faces;
}
pair<ld, ld> hull3d_area_vol(const vector<P3>& p, const vector<array<int, 3>>& faces) {
    if (p.empty()) return {0, 0};
    ld area = 0, vol = 0;
    for (auto [a, b, c] : faces) {
        P3 cr = cross3(p[b] - p[a], p[c] - p[a]);
        area += 0.5L * len3(cr), vol += dot3(p[a] - p[0], cr) / 6.0L;
    }
    return {area, fabsl(vol)};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
