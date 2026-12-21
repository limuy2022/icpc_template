#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// O(n log n) 半平面交：保留有向直线 p -> p+v 的左侧，返回逆时针凸多边形顶点
struct HLine {
    Point p, v;
    ld ang;
    HLine(Point a = {}, Point b = {}) : p(a), v(b - a), ang(0) {
        // 单位化方向向量，使叉积/点积与距离判定摆脱两点间距尺度影响。
        ld l = length(v);
        if (l > 0) v = v / l, ang = atan2l(v.y, v.x);
    }
};
Point hline_inter(HLine a, HLine b) {
    return a.p + a.v * (cross(b.p - a.p, b.v) / cross(a.v, b.v));
}
bool on_right(HLine l, Point p) {
    return sgn(cross(l.v, p - l.p)) < 0;
}
vector<Point> half_plane_intersection(vector<HLine> lines) {
    for (const auto& l : lines)
        if (length(l.v) == 0) return {};
    sort(lines.begin(), lines.end(),
         [](const HLine& a, const HLine& b) { return a.ang < b.ang; });
    // 同向平行线只保留最靠左的一条，否则相邻直线无法求交。
    vector<HLine> u;
    for (const auto& l : lines) {
        if (!u.empty() && sgn(cross(u.back().v, l.v)) == 0 &&
            sgn(dot(u.back().v, l.v)) > 0) {
            if (sgn(cross(u.back().v, l.p - u.back().p)) > 0) u.back() = l;
        } else
            u.push_back(l);
    }
    if (u.size() > 1 && sgn(cross(u.back().v, u.front().v)) == 0 &&
        sgn(dot(u.back().v, u.front().v)) > 0) {
        if (sgn(cross(u.front().v, u.back().p - u.front().p)) > 0) u.front() = u.back();
        u.pop_back();
    }
    int n = (int)u.size(), h = 0, t = -1;
    vector<HLine> q(n);
    for (const auto& l : u) {
        // 若队尾交点在新线右侧，末条约束失效；队首同理。
        while (h < t && on_right(l, hline_inter(q[t - 1], q[t]))) --t;
        while (h < t && on_right(l, hline_inter(q[h], q[h + 1]))) ++h;
        q[++t] = l;
        if (h < t && sgn(cross(q[t - 1].v, q[t].v)) <= 0) return {};
    }
    // 扫完后还要用首尾约束相互裁剪，才能闭合多边形。
    while (h + 1 < t && on_right(q[h], hline_inter(q[t - 1], q[t]))) --t;
    while (h + 1 < t && on_right(q[t], hline_inter(q[h], q[h + 1]))) ++h;
    if (t - h + 1 < 3) return {};
    vector<Point> poly;
    for (int i = h; i <= t; ++i) {
        int j = (i == t ? h : i + 1);
        if (sgn(cross(q[i].v, q[j].v)) <= 0) return {};
        Point pt = hline_inter(q[i], q[j]);
        // 合并三线共点与退化点/线段产生的重复交点。
        if (poly.empty() || sgn(length(poly.back() - pt)) > 0) poly.push_back(pt);
    }
    while (poly.size() > 1 && sgn(length(poly.front() - poly.back())) == 0)
        poly.pop_back();
    return poly;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
