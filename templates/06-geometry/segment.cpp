#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
ld point_segment_distance(Point p, Point a, Point b) {
    Point v = b - a;
    if (!sgn(length(v))) return length(p - a);
    ld t = clamp(dot(p - a, v) / norm2(v), 0.0L, 1.0L);
    return length(p - (a + v * t));
}
bool on_segment(Point p, Point a, Point b) { // 线性距离判边界，防平方量纲误差
    return sgn(point_segment_distance(p, a, b)) == 0;
}
bool segments_intersect(Point a, Point b, Point c, Point d) {
    if (on_segment(a, c, d) || on_segment(b, c, d) || on_segment(c, a, b) ||
        on_segment(d, a, b))
        return true;
    ld la = length(b - a), lc = length(d - c);
    if (!sgn(la) || !sgn(lc)) return false;
    // 叉积除边长化为线性垂距后判严格跨立，消除尺度影响。
    int x = sgn(cross(b - a, c - a) / la), y = sgn(cross(b - a, d - a) / la);
    int z = sgn(cross(d - c, a - c) / lc), w = sgn(cross(d - c, b - c) / lc);
    return x * y < 0 && z * w < 0;
}
optional<Point> line_intersection(Point a, Point v, Point b, Point w) {
    ld den = cross(v, w);
    if (fabsl(den) <= EPS * length(v) * length(w)) return nullopt;
    return a + v * (cross(b - a, w) / den);
}
Point projection(Point p, Point a, Point b) {
    Point v = b - a;
    return sgn(length(v)) ? a + v * (dot(p - a, v) / norm2(v)) : a;
}
Point reflect(Point p, Point a, Point b) {
    return projection(p, a, b) * 2 - p;
}
ld point_line_distance(Point p, Point a, Point b) {
    ld d = length(b - a);
    return sgn(d) ? fabsl(cross(b - a, p - a)) / d : length(p - a);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
