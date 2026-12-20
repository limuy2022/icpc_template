#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
vector<Point> convex_hull(vector<Point> p) {
    sort(p.begin(), p.end(), lex_less);
    p.erase(unique(p.begin(), p.end(),
                   [](Point a, Point b) {
                       return sgn(a.x - b.x) == 0 && sgn(a.y - b.y) == 0;
                   }),
            p.end());
    int n = p.size();
    if (n <= 1) return p;
    vector<Point> h;
    // 只保留左转，叉积为 0 也弹出，因此边上只留端点。
    for (int i = 0; i < n; ++i) {
        while (h.size() >= 2 &&
               sgn(cross(h.back() - h[h.size() - 2], p[i] - h.back())) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    // 复用下凸壳末尾的 p[n-1]，t 保护下凸壳不被弹出。
    int t = (int)h.size() + 1;
    for (int i = n - 2; i >= 0; --i) {
        while ((int)h.size() >= t &&
               sgn(cross(h.back() - h[h.size() - 2], p[i] - h.back())) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back(); // 去掉末尾重复的起点 p[0]
    return h;
}
// 将有序非严格凸包 O(n) 清洗为逆时针严格凸包（去重、去共线、必要时反转）。
vector<Point> clean_convex(const vector<Point>& raw) {
    auto same = [](Point a, Point b) {
        return sgn(a.x - b.x) == 0 && sgn(a.y - b.y) == 0;
    };
    vector<Point> p;
    for (Point q : raw)
        if (p.empty() || !same(p.back(), q)) p.push_back(q);
    while (p.size() > 1 && same(p.front(), p.back())) p.pop_back();
    int n = (int)p.size();
    if (n <= 1) return p;
    ld area2 = 0;
    for (int i = 0; i < n; ++i) area2 += cross(p[i], p[(i + 1) % n]);
    if (sgn(area2) == 0) { // 全共线退化：仅保留两端极点
        auto [lo, hi] = minmax_element(p.begin(), p.end(), lex_less);
        return same(*lo, *hi) ? vector<Point>{*lo} : vector<Point>{*lo, *hi};
    }
    if (area2 < 0) reverse(p.begin(), p.end());
    vector<Point> h;
    for (int i = 0; i < n; ++i)
        if (sgn(cross(p[i] - p[(i + n - 1) % n], p[(i + 1) % n] - p[i])) > 0)
            h.push_back(p[i]);
    return h;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
