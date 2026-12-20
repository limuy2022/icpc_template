#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// 四指针旋转卡壳求逆时针严格凸包的 {最小外接矩形面积, 最小外接矩形周长}，O(n)
pair<ld, ld> min_bounding_box(const vector<Point>& p) {
    int n = (int)p.size();
    if (n <= 1) return {0, 0};
    if (n == 2) return {0, 2 * length(p[1] - p[0])};
    ld area = numeric_limits<ld>::infinity(), perim = area;
    int t = 1, r = 1, l = 1;
    for (int i = 0; i < n; ++i) {
        Point e = p[(i + 1) % n] - p[i];
        ld elen = length(e);
        // 顶、右、左三个极值指针随底边逆时针旋转均单调前进。
        while (sgn(cross(e, p[(t + 1) % n] - p[t])) > 0) t = (t + 1) % n;
        while (sgn(dot(e, p[(r + 1) % n] - p[r])) > 0) r = (r + 1) % n;
        if (i == 0) l = t; // 首边从顶指针起找左极值，避免卡在底边起点
        while (sgn(dot(e, p[(l + 1) % n] - p[l])) < 0) l = (l + 1) % n;
        ld h = cross(e, p[t] - p[i]) / elen;
        ld w = dot(e, p[r] - p[l]) / elen;
        area = min(area, w * h);
        perim = min(perim, 2 * (w + h));
    }
    return {area, perim};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
