#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
vector<Point> clip_left(const vector<Point>& poly, Point a, Point b) {
    vector<Point> res;
    int n = (int)poly.size();
    Point v = b - a;
    ld vl = length(v);
    if (sgn(vl) == 0) return poly;
    v = v / vl; // 单位化方向，使有向距离 dp, dq 为线性量纲
    auto push = [&](Point x) {
        if (res.empty() || sgn(length(res.back() - x)) > 0) res.push_back(x);
    };
    for (int i = 0; i < n; ++i) {
        Point p = poly[i], q = poly[(i + 1) % n];
        ld dp = cross(v, p - a), dq = cross(v, q - a);
        int sp = sgn(dp), sq = sgn(dq);
        // 保留左侧及边界点，仅严格跨线才加交点；push 同步防退化线段重复顶点。
        if (sp >= 0) push(p);
        if (sp * sq < 0) push(p + (q - p) * (dp / (dp - dq)));
    }
    while (res.size() > 1 && sgn(length(res.front() - res.back())) == 0) res.pop_back();
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
