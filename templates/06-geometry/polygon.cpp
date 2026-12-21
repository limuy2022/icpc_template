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
    Point o = p[0], c{0, 0};
    ld s = 0;
    for (int i = 0, n = (int)p.size(); i < n; ++i) {
        Point a = p[i] - o, b = p[(i + 1) % n] - o;
        ld cr = cross(a, b);
        c = c + (a + b) * cr, s += cr;
    }
    return o + c / (3 * s); // 需面积非零
}
int point_in_polygon(Point q, const vector<Point>& p) {
    int winding = 0;
    for (int i = 0, n = (int)p.size(); i < n; ++i) {
        Point a = p[i], b = p[(i + 1) % n];
        if (on_segment(q, a, b)) return 0; // boundary
        ld cr = cross(b - a, q - a); // 边界已判，纵坐标与叉积均精确比较
        if (a.y <= q.y && b.y > q.y && cr > 0) ++winding;
        if (b.y <= q.y && a.y > q.y && cr < 0) --winding;
    }
    return winding ? 1 : -1; // inside / outside
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
