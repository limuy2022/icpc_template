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
    ld d = max({x1 - x0, y1 - y0, 1.0L});
    vector<Point> p = pts;
    // 构造严格包住所有点的超大逆时针三角形 (n, n+1, n+2)。
    p.push_back({cx - 20 * d, cy - 20 * d});
    p.push_back({cx + 40 * d, cy - 20 * d});
    p.push_back({cx - 20 * d, cy + 40 * d});
    vector<array<int, 3>> tris = {{n, n + 1, n + 2}}, keep;
    vector<pair<int, int>> edges;
    for (int i = 0; i < n; ++i) {
        keep.clear(), edges.clear();
        for (auto& t : tris) {
            if (sgn(incircle(p[t[0]], p[t[1]], p[t[2]], p[i])) > 0) {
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
