#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "minimum-enclosing-circle.cpp"
#endif // PDF: endhide
// 直线 a->b 与圆 c 的交点（0、1 或 2 个）
vector<Point> circle_line_inter(Circle c, Point a, Point b) {
    Point v = b - a;
    ld vl = length(v);
    if (sgn(vl) == 0) return {};
    Point pr = a + v * (dot(c.o - a, v) / norm2(v));
    ld d = length(c.o - pr); // 线性距离与半径比较，避免平方量纲放大/缩小误差
    if (sgn(d - c.r) > 0) return {};
    if (sgn(d - c.r) == 0) return {pr};
    ld h = sqrtl(max(0.0L, c.r * c.r - d * d));
    Point dir = v * (h / vl);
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
    // 两圆公共弦垂直于圆心连线，相切或弦半长为 0 时只返回一个切点。
    if (sgn(dist - (a.r + b.r)) == 0 || sgn(dist - fabsl(a.r - b.r)) == 0 ||
        sgn(h) == 0)
        return {mid};
    Point off = perp(d) * (h / dist);
    return {mid + off, mid - off};
}
// 点 p 到圆 c 的切点（点在圆内返回空，在圆上返回 {p}，在圆外返回 2 个切点）
vector<Point> point_circle_tangents(Point p, Circle c) {
    Point d = p - c.o;
    ld dist = length(d);
    if (sgn(dist - c.r) < 0) return {};
    if (sgn(dist - c.r) == 0) return {p};
    if (sgn(c.r) == 0) return {c.o}; // 退化为零半径圆时仅 1 个切点
    ld d2 = norm2(d), r2 = c.r * c.r, h = sqrtl(max(0.0L, d2 - r2));
    Point base = c.o + d * (r2 / d2), off = perp(d) * (c.r * h / d2);
    return {base + off, base - off};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
