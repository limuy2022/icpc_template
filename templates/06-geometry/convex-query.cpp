#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "segment.cpp"
#endif // PDF: endhide
// 凸多边形 O(log n) 点包含、方向极值点与外点切线（p 为逆时针严格凸包）
int point_in_convex(Point q, const vector<Point>& p) {
    int n = (int)p.size();
    if (n == 0) return -1;
    if (n == 1) return sgn(length(q - p[0])) == 0 ? 0 : -1;
    if (n == 2) return on_segment(q, p[0], p[1]) ? 0 : -1;
    auto side = [](Point a, Point b, Point x) {
        return sgn(cross(b - a, x - a) / length(b - a));
    };
    int s1 = side(p[0], p[1], q), s2 = side(p[0], p[n - 1], q);
    if (s1 < 0 || s2 > 0) return -1;
    if (s1 == 0) return on_segment(q, p[0], p[1]) ? 0 : -1;
    if (s2 == 0) return on_segment(q, p[0], p[n - 1]) ? 0 : -1;
    // 以 p[0] 为扇心二分，定位 q 所在的三角形扇区 (p[0], p[l], p[l+1])。
    int l = 1, r = n - 2;
    while (l < r) {
        int m = (l + r + 1) >> 1;
        if (cross(p[m] - p[0], q - p[0]) >= 0)
            l = m;
        else
            r = m - 1;
    }
    return side(p[l], p[l + 1], q); // 1 内部，0 边界，-1 外部
}
// 环上单峰极值通用二分：better(a, b) 为真表示顶点 a 严格优于顶点 b。
template <class F> int cyclic_max(int n, F better) {
    int l = 0, r = n;
    while (r - l > 1) {
        int m = (l + r) >> 1;
        bool u0 = better(l + 1, l), um = better(m + 1, m);
        if (u0 ? (!um || better(l, m)) : (!um && better(m, l)))
            r = m;
        else
            l = m;
    }
    return better(l, r) ? l % n : r % n;
}
// 返回凸包沿方向 dir 点积最大的顶点下标（n >= 1）。
int convex_extreme(const vector<Point>& p, Point dir) {
    int n = (int)p.size();
    return cyclic_max(n,
                      [&](int a, int b) { return dot(p[a % n] - p[b % n], dir) > 0; });
}
// 严格外部点 q 到凸包的两条切线顶点 {右切点, 左切点}；点在内部/边界返回 {-1, -1}。
pair<int, int> convex_tangents(const vector<Point>& p, Point q) {
    int n = (int)p.size();
    if (n < 2 || point_in_convex(q, p) >= 0) return {-1, -1};
    int rt = cyclic_max(
        n, [&](int a, int b) { return cross(p[a % n] - q, p[b % n] - q) > 0; });
    int lt = cyclic_max(
        n, [&](int a, int b) { return cross(p[a % n] - q, p[b % n] - q) < 0; });
    return {rt, lt};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
