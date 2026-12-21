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
    ld tol = max(EPS, c.r * 1e-15L);
    return c.r < 0 || length(p - c.o) > c.r + tol;
}
Circle through_three(Point a, Point b, Point c) {
    Point u = b - a, v = c - a;
    ld den = 2 * cross(u, v);
    // 按归一化叉积判共线，避免小/细长锐角三角形退化返回 +inf。
    if (fabsl(den) <= EPS * length(u) * length(v)) {
        Circle best = diameter_circle(a, b);
        for (Circle q : {diameter_circle(a, c), diameter_circle(b, c)})
            if (q.r > best.r) best = q;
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
