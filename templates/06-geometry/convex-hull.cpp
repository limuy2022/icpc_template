#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// 右转或向前共线弹出中间点 b；180 度尖点（dot <= 0）保留。
// 整点版用 ll+i128 判 cross(b-a, c-b) <= 0，无 EPS，见 int_convex_hull。
bool hull_bad(Point a, Point b, Point c) {
    Point u = b - a, v = c - b;
    ld cr = cross(u, v);
    return cr <= 0 || (dot(u, v) > 0 && cr <= EPS * length(u) * length(v));
}
vector<Point> convex_hull(vector<Point> p) {
    sort(p.begin(), p.end(), lex_less);
    p.erase(unique(p.begin(), p.end(),
                   [](Point a, Point b) { return a.x == b.x && a.y == b.y; }),
            p.end());
    int n = (int)p.size();
    if (n <= 1) return p;
    vector<Point> h, res;
    for (int i = 0; i < n; ++i) {
        while (h.size() >= 2 && hull_bad(h[h.size() - 2], h.back(), p[i])) h.pop_back();
        h.push_back(p[i]);
    }
    int t = (int)h.size() + 1; // 保护下凸壳不被上凸壳弹出
    for (int i = n - 2; i >= 0; --i) {
        while ((int)h.size() >= t && hull_bad(h[h.size() - 2], h.back(), p[i]))
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    // 清理环上距离 <= EPS 的相邻近重点（如排序时不相邻的近重点）。
    for (Point q : h)
        if (res.empty() || sgn(length(res.back() - q)) > 0) res.push_back(q);
    while (res.size() > 1 && !sgn(length(res.front() - res.back()))) res.pop_back();
    return res;
}
// 有序非严格凸包 O(n) 清洗为逆时针严格凸包（去重、栈去共线、必要时反转）。
vector<Point> clean_convex(const vector<Point>& raw) {
    auto same = [](Point a, Point b) { return !sgn(length(a - b)); };
    vector<Point> p, h;
    for (Point q : raw)
        if (p.empty() || !same(p.back(), q)) p.push_back(q);
    while (p.size() > 1 && same(p.front(), p.back())) p.pop_back();
    int n = (int)p.size(), st = 0;
    if (n <= 1) return p;
    ld area2 = 0, span = 0;
    for (int i = 0; i < n; ++i)
        area2 += cross(p[i] - p[0], p[(i + 1) % n] - p[0]),
            span = max(span, length(p[i] - p[0]));
    if (fabsl(area2) <= EPS * span * span) {
        auto [lo, hi] = minmax_element(p.begin(), p.end(), lex_less);
        return same(*lo, *hi) ? vector<Point>{*lo} : vector<Point>{*lo, *hi};
    }
    if (area2 < 0) reverse(p.begin(), p.end());
    for (Point q : p) {
        while (h.size() >= 2 && hull_bad(h[h.size() - 2], h.back(), q)) h.pop_back();
        h.push_back(q);
    }
    while (h.size() >= 3 && hull_bad(h[h.size() - 2], h.back(), h[0])) h.pop_back();
    while ((int)h.size() - st >= 3 && hull_bad(h.back(), h[st], h[st + 1])) ++st;
    return vector<Point>(h.begin() + st, h.end());
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
