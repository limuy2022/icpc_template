#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "segment.cpp"
#include "polygon.cpp"
#endif // PDF: endhide
// 线段 ab 与 cd 的最短距离，相交或重合返回 0。
ld seg_dist(Point a, Point b, Point c, Point d) {
    if (segments_intersect(a, b, c, d)) return 0;
    return min({point_segment_distance(a, c, d), point_segment_distance(b, c, d),
                point_segment_distance(c, a, b), point_segment_distance(d, a, b)});
}
// 扫描 a 的每条边，反平行支撑同时更新最远平方 mx、最近距离 mn 与分离标记 sep。
void calipers(const vector<Point>& a, const vector<Point>& b, ld& mx, ld& mn,
              bool& sep) {
    int n = (int)a.size(), m = (int)b.size(), j = 0;
    Point e0 = a[1] - a[0];
    ld e0l = length(e0);
    for (int k = 1; k < m; ++k)
        if (cross(e0, b[k] - b[j]) > 0) j = k;
    // 首边与 b 平行时退到平行边起点，避免漏掉该端点。
    if (sgn(cross(e0, b[(j + m - 1) % m] - b[j]) / e0l) == 0) j = (j + m - 1) % m;
    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        Point e = a[ni] - a[i];
        ld elen = length(e);
        // 用原始叉积推进并限步数，防止短边卡死导致误判分离轴。
        for (int s = 0; s < m && cross(e, b[(j + 1) % m] - b[j]) > 0; ++s)
            j = (j + 1) % m;
        // b 最大有向高度 < 0 说明 b 全在边 e 严格外侧，存在分离轴。
        if (sgn(cross(e, b[j] - a[i]) / elen) < 0) sep = true;
        mn = min(mn, point_segment_distance(b[j], a[i], a[ni]));
        if (sgn(cross(e, b[(j + 1) % m] - b[j]) / elen) == 0)
            mn = min(mn, point_segment_distance(b[(j + 1) % m], a[i], a[ni]));
        for (int v : {j, (j + 1) % m})
            mx = max({mx, norm2(a[i] - b[v]), norm2(a[ni] - b[v])});
    }
}
// 两逆时针严格凸包最远距离平方，O(n + m)；任一为空返回 -1。
ld convex_max_dist2(const vector<Point>& a, const vector<Point>& b) {
    if (a.empty() || b.empty()) return -1;
    ld mx = 0, mn = numeric_limits<ld>::infinity();
    bool sep = false;
    if (a.size() < 3 || b.size() < 3) {
        for (Point p : a)
            for (Point q : b) mx = max(mx, norm2(p - q));
        return mx;
    }
    calipers(a, b, mx, mn, sep);
    calipers(b, a, mx, mn, sep);
    return mx;
}
// 两逆时针严格凸包最近距离，O(n + m)；相交/包含返回 0，空返回 -1。
ld convex_min_dist(const vector<Point>& a, const vector<Point>& b) {
    if (a.empty() || b.empty()) return -1;
    if (a.size() < 3 || b.size() < 3) {
        if (a.size() >= 3)
            for (Point q : b)
                if (point_in_polygon(q, a) >= 0) return 0;
        if (b.size() >= 3)
            for (Point p : a)
                if (point_in_polygon(p, b) >= 0) return 0;
        ld mn = numeric_limits<ld>::infinity();
        int n = (int)a.size(), m = (int)b.size();
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                mn = min(mn, seg_dist(a[i], a[(i + 1) % n], b[j], b[(j + 1) % m]));
        return mn;
    }
    ld mx = 0, mn = numeric_limits<ld>::infinity();
    bool sep = false;
    calipers(a, b, mx, mn, sep);
    calipers(b, a, mx, mn, sep);
    return sep ? mn : 0; // 两凸包无任何分离边等价于相交或包含
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
