#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "minimum-enclosing-circle.cpp"
#endif // PDF: endhide
// 直线 a->b 与圆 c 的交点（0、1 或 2 个）
vector<Point> circle_line_inter(Circle c, Point a, Point b) {
    Point v = b - a;
    Point pr = a + v * (dot(c.o - a, v) / norm2(v));
    ld d2 = norm2(c.o - pr), r2 = c.r * c.r;
    if (sgn(d2 - r2) > 0) return {};
    ld h = sqrtl(max(0.0L, r2 - d2));
    if (sgn(h) == 0) return {pr};
    Point dir = v * (h / length(v));
    return {pr - dir, pr + dir};
}
// 两非同心圆的交点（0、1 或 2 个）
vector<Point> circle_circle_inter(Circle a, Circle b) {
    Point d = b.o - a.o;
    ld dist = length(d);
    if (sgn(dist) == 0 || sgn(dist - (a.r + b.r)) > 0 ||
        sgn(dist - fabsl(a.r - b.r)) < 0)
        return {};
    ld x = (dist * dist + a.r * a.r - b.r * b.r) / (2 * dist);
    ld h = sqrtl(max(0.0L, a.r * a.r - x * x));
    Point mid = a.o + d * (x / dist);
    // 两圆公共弦垂直于圆心连线，弦半长为 0 时只返回一个切点。
    if (sgn(h) == 0) return {mid};
    Point off = perp(d) * (h / dist);
    return {mid + off, mid - off};
}
// 点 p 到圆 c 的切点（点在圆内返回空，在圆上返回 {p}，在圆外返回 2 个切点）
vector<Point> point_circle_tangents(Point p, Circle c) {
    Point d = p - c.o;
    ld d2 = norm2(d), r2 = c.r * c.r;
    if (sgn(d2 - r2) < 0) return {};
    if (sgn(d2 - r2) == 0) return {p};
    ld h = sqrtl(max(0.0L, d2 - r2));
    Point base = c.o + d * (r2 / d2), off = perp(d) * (c.r * h / d2);
    return {base + off, base - off};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
