#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "minimum-enclosing-circle.cpp"
#endif // PDF: endhide
// 两圆面积交
ld circle_circle_area(Circle a, Circle b) {
    ld d = length(b.o - a.o);
    if (sgn(d - (a.r + b.r)) >= 0) return 0;
    if (sgn(d - fabsl(a.r - b.r)) <= 0) {
        ld r = min(a.r, b.r);
        return PI * r * r;
    }
    ld t1 = acosl(clamp((d * d + a.r * a.r - b.r * b.r) / (2 * d * a.r), -1.0L, 1.0L));
    ld t2 = acosl(clamp((d * d + b.r * b.r - a.r * a.r) / (2 * d * b.r), -1.0L, 1.0L));
    return a.r * a.r * t1 + b.r * b.r * t2 - d * a.r * sinl(t1);
}
// 两圆公切线：返回每条公切线在 (a, b) 上的切点对（先外后内；相切时 pa == pb）
vector<pair<Point, Point>> circle_circle_tangents(Circle a, Circle b) {
    Point v = b.o - a.o;
    ld dist = length(v), d2 = norm2(v);
    if (sgn(dist) == 0) return {}; // 同心圆无有限条公切线
    vector<pair<Point, Point>> res;
    // sign = 1 求外公切线（同侧法向），sign = -1 求内公切线（异侧法向）。
    for (int sign : {1, -1}) {
        if (sign == -1 && (sgn(a.r) == 0 || sgn(b.r) == 0)) break; // 零半径不重复算内切
        ld dr = a.r - sign * b.r;
        if (sgn(dist - fabsl(dr)) < 0) continue; // 线性距离判存在性
        ld h = sqrtl(max(0.0L, d2 - dr * dr));
        bool tan = (sgn(dist - fabsl(dr)) == 0 || sgn(h) == 0);
        for (int s : {-1, 1}) {
            Point n = (v * dr + perp(v) * (tan ? 0.0L : h * s)) / d2;
            res.push_back({a.o + n * a.r, b.o + n * (sign * b.r)});
            if (tan || (sgn(a.r) == 0 && sgn(b.r) == 0)) break;
        }
    }
    return res;
}
// 圆 c 与简单多边形 p 的面积交（不要求凸，正负有向面积累加后取绝对值）
ld circle_polygon_area(Circle c, const vector<Point>& p) {
    if (sgn(c.r) <= 0) return 0;
    int n = (int)p.size();
    ld ans = 0, r2 = c.r * c.r;
    for (int i = 0; i < n; ++i) {
        Point a = p[i] - c.o, b = p[(i + 1) % n] - c.o, v = b - a;
        ld vl = length(v);
        vector<ld> ts = {0, 1};
        // 用垂足距离求弦参数，避免判别式四次方量纲在小圆/短边下失效。
        if (vl > 0) {
            ld t0 = -dot(a, v) / (vl * vl), d = length(a + v * t0);
            if (d < c.r) {
                ld dt = sqrtl(max(0.0L, r2 - d * d)) / vl;
                for (ld t : {t0 - dt, t0 + dt})
                    if (t > 0 && t < 1) ts.push_back(t);
            }
        }
        sort(ts.begin(), ts.end());
        for (int j = 0; j + 1 < (int)ts.size(); ++j) {
            Point u = a + v * ts[j], w = a + v * ts[j + 1];
            // 子段中点在圆内贡献三角形面积，在圆外贡献圆心角扇形面积。
            if (length((u + w) * 0.5L) <= c.r)
                ans += cross(u, w) * 0.5L;
            else
                ans += 0.5L * r2 * atan2l(cross(u, w), dot(u, w));
        }
    }
    return fabsl(ans);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
