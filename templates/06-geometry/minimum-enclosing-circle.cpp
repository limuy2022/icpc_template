#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
struct Circle {
    Point o;
    ld r;
};
Circle diameter_circle(Point a, Point b) {
    return {(a + b) / 2, length(a - b) / 2};
}
bool outside(Circle c, Point p) {
    return c.r < 0 || norm2(p - c.o) > (c.r + EPS) * (c.r + EPS);
}
Circle through_three(Point a, Point b, Point c) {
    Point u = b - a, v = c - a;
    ld den = 2 * cross(u, v);
    // 三点共线时没有有限外接圆，改试以两点为直径的圆。
    if (sgn(den) == 0) {
        Circle best{{0, 0}, numeric_limits<ld>::infinity()};
        for (Circle q :
             {diameter_circle(a, b), diameter_circle(a, c), diameter_circle(b, c)})
            if (!outside(q, a) && !outside(q, b) && !outside(q, c) && q.r < best.r)
                best = q;
        return best;
    }
    Point o = a + (perp(u) * norm2(v) - perp(v) * norm2(u)) / den;
    return {o, length(o - a)};
}
Circle smallest_circle(vector<Point> p) {
    static mt19937 rng(random_device{}());
    shuffle(p.begin(), p.end(), rng);
    Circle c{{0, 0}, -1};
    // 新点在旧圆外时必在新圆周上，内层只需重算此前的点。
    for (int i = 0; i < (int)p.size(); ++i)
        if (outside(c, p[i])) {
            c = {p[i], 0};
            for (int j = 0; j < i; ++j)
                if (outside(c, p[j])) {
                    c = diameter_circle(p[i], p[j]);
                    for (int k = 0; k < j; ++k)
                        if (outside(c, p[k])) c = through_three(p[i], p[j], p[k]);
                }
        }
    return c;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
