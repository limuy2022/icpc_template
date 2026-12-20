#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "geometry-3d.cpp"
#endif // PDF: endhide
// 三维基础（旋转、线面交、面面交、异面线/线段距离）与球面几何
P3 rotate3(P3 p, P3 axis, ld rad) { // Rodrigues 公式：绕轴 axis 右手逆时针转 rad
    P3 k = axis * (1.0L / len3(axis));
    ld c = cosl(rad), s = sinl(rad);
    return p * c + cross3(k, p) * s + k * (dot3(k, p) * (1 - c));
}
optional<P3> line_plane_inter(P3 a, P3 v, P3 p0, P3 n) {
    ld den = dot3(v, n);
    if (sgn(den) == 0) return nullopt; // 平行或在面内
    return a + v * (dot3(p0 - a, n) / den);
}
// 两平面 (p1, n1) 与 (p2, n2) 的交线 {线上一点, 方向向量}；平行/重合返回空
optional<pair<P3, P3>> plane_plane_inter(P3 p1, P3 n1, P3 p2, P3 n2) {
    P3 dir = cross3(n1, n2);
    ld d2 = dot3(dir, dir);
    if (sgn(d2) == 0) return nullopt;
    ld c1 = dot3(p1, n1), c2 = dot3(p2, n2);
    return make_pair(cross3(n2 * c1 - n1 * c2, dir) * (1.0L / d2), dir);
}
ld dist_line_line_3d(P3 a, P3 u, P3 b, P3 v) {
    P3 cr = cross3(u, v);
    ld cl = len3(cr);
    if (sgn(cl) == 0) return len3(cross3(b - a, u)) / len3(u);
    return fabsl(dot3(b - a, cr)) / cl;
}
ld dist_point_seg_3d(P3 p, P3 a, P3 b) {
    P3 v = b - a;
    ld d2 = dot3(v, v);
    if (sgn(d2) == 0) return len3(p - a);
    ld t = clamp(dot3(p - a, v) / d2, 0.0L, 1.0L);
    return len3(p - (a + v * t));
}
ld dist_seg_seg_3d(P3 a, P3 b, P3 c, P3 d) {
    P3 u = b - a, v = d - c, w = a - c;
    ld uu = dot3(u, u), uv = dot3(u, v), vv = dot3(v, v);
    ld uw = dot3(u, w), vw = dot3(v, w), den = uu * vv - uv * uv;
    ld ans = min({dist_point_seg_3d(a, c, d), dist_point_seg_3d(b, c, d),
                  dist_point_seg_3d(c, a, b), dist_point_seg_3d(d, a, b)});
    if (sgn(den) > 0) { // 若两直线最近点同时落在两线段内部，则更新答案
        ld s = (uv * vw - vv * uw) / den, t = (uu * vw - uv * uw) / den;
        if (s >= 0 && s <= 1 && t >= 0 && t <= 1)
            ans = min(ans, len3((a + u * s) - (c + v * t)));
    }
    return ans;
}
P3 sphere_pos(ld lat, ld lon, ld r = 1) { // 经纬度（弧度）转球面三维坐标
    return {r * cosl(lat) * cosl(lon), r * cosl(lat) * sinl(lon), r * sinl(lat)};
}
ld sphere_dist(P3 a, P3 b, ld r) { // 球心在原点、半径 r 的球面大圆距离
    return r * atan2l(len3(cross3(a, b)), dot3(a, b));
}
ld sphere_tri_area(P3 a, P3 b, P3 c, ld r) { // Girard 定理求球面三角形面积
    auto ang = [](P3 x, P3 y, P3 z) {
        P3 n1 = cross3(x, y), n2 = cross3(x, z);
        return atan2l(len3(cross3(n1, n2)), dot3(n1, n2));
    };
    return r * r * (ang(a, b, c) + ang(b, c, a) + ang(c, a, b) - PI);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
