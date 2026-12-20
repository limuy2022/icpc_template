#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "segment.cpp"
#endif // PDF: endhide
ld polygon_area(const vector<Point>& p) {
    ld s = 0;
    int n = (int)p.size();
    for (int i = 0; i < n; ++i) s += cross(p[i], p[(i + 1) % n]);
    return fabsl(s) * 0.5L;
}
Point polygon_centroid(const vector<Point>& p) {
    Point c{0, 0};
    ld s = 0;
    int n = (int)p.size();
    for (int i = 0; i < n; ++i) {
        ld cr = cross(p[i], p[(i + 1) % n]);
        c = c + (p[i] + p[(i + 1) % n]) * cr, s += cr;
    }
    return c / (3 * s); // 需面积非零
}
int point_in_polygon(Point q, const vector<Point>& p) {
    int winding = 0, n = (int)p.size();
    for (int i = 0; i < n; ++i) {
        Point a = p[i], b = p[(i + 1) % n];
        if (on_segment(q, a, b)) return 0; // boundary
        int side = sgn(cross(b - a, q - a));
        // 射线穿过顶点时只计一侧的边，故纵坐标用半开区间。
        if (a.y <= q.y && b.y > q.y && side > 0) ++winding;
        if (b.y <= q.y && a.y > q.y && side < 0) --winding;
    }
    return winding ? 1 : -1; // inside / outside
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
