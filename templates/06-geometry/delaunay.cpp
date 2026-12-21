#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "incircle.cpp"
#endif // PDF: endhide
// Bowyer-Watson Delaunay 三角剖分（O(n^2)，输入无重点，返回逆时针三角形下标）
vector<array<int, 3>> delaunay(const vector<Point>& pts) {
    int n = (int)pts.size();
    if (n < 3) return {};
    ld x0 = pts[0].x, x1 = x0, y0 = pts[0].y, y1 = y0;
    for (Point q : pts)
        x0 = min(x0, q.x), x1 = max(x1, q.x), y0 = min(y0, q.y), y1 = max(y1, q.y);
    ld cx = (x0 + x1) * 0.5L, cy = (y0 + y1) * 0.5L;
    ld sc = max(x1 - x0, y1 - y0);
    if (sc == 0) return {};
    // 坐标归一化到 [-0.5, 0.5]^2，消除四次方 incircle 的尺度溢出与共圆噪声。
    vector<Point> p(n);
    for (int i = 0; i < n; ++i) p[i] = {(pts[i].x - cx) / sc, (pts[i].y - cy) / sc};
    // 三个符号无穷远顶点（等长方向），按 M->+inf 极限判空圆，永不吞凸包边。
    Point inf_u[3] = {
        {1, 0}, {-0.5L, sqrtl(3.0L) * 0.5L}, {-0.5L, -sqrtl(3.0L) * 0.5L}};
    auto bad_tri = [&](array<int, 3> t, int q) -> bool {
        int sup = (t[0] >= n) + (t[1] >= n) + (t[2] >= n);
        if (sup == 3) return true;
        if (sup == 0) return incircle(p[t[0]], p[t[1]], p[t[2]], p[q]) > 1e-13L;
        if (sup == 1) {
            while (t[2] < n) t = {t[1], t[2], t[0]};
            ld cr = cross(p[t[1]] - p[t[0]], p[q] - p[t[0]]);
            if (fabsl(cr) > 1e-14L) return cr > 0;
            return dot(p[q] - p[t[0]], p[q] - p[t[1]]) < 0;
        }
        while (t[0] >= n) t = {t[1], t[2], t[0]};
        return cross(inf_u[t[1] - n] - inf_u[t[2] - n], p[q] - p[t[0]]) > 0;
    };
    vector<array<int, 3>> tris = {{n, n + 1, n + 2}}, keep;
    vector<pair<int, int>> edges;
    for (int i = 0; i < n; ++i) {
        keep.clear(), edges.clear();
        for (auto& t : tris) {
            if (bad_tri(t, i)) {
                for (int k = 0; k < 3; ++k) edges.push_back({t[k], t[(k + 1) % 3]});
            } else
                keep.push_back(t);
        }
        // 仅属于一个坏三角形的有向边构成空腔边界，反向边成对抵消。
        sort(edges.begin(), edges.end());
        for (auto [u, v] : edges) {
            if (!binary_search(edges.begin(), edges.end(), make_pair(v, u)))
                keep.push_back({u, v, i});
        }
        tris.swap(keep);
    }
    vector<array<int, 3>> res;
    for (auto& t : tris)
        if (t[0] < n && t[1] < n && t[2] < n) res.push_back(t);
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
