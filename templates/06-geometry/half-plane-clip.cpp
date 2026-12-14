#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
vector<Point> clip_left(const vector<Point>& poly, Point a, Point b) {
    vector<Point> res;
    int n = (int)poly.size();
    Point v = b - a; // 非零方向向量
    for (int i = 0; i < n; ++i) {
        Point p = poly[i], q = poly[(i + 1) % n];
        ld dp = cross(v, p - a), dq = cross(v, q - a);
        int sp = sgn(dp), sq = sgn(dq);
        // 保留左侧及边界点，只有严格跨线才另加交点，避免重复。
        if (sp >= 0) res.push_back(p);
        if (sp * sq < 0) res.push_back(p + (q - p) * (dp / (dp - dq)));
    }
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
