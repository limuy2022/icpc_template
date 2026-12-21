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
        // 用原始叉积/点积推进并限步数，避免短边或高边数凸包因 EPS 卡死。
        for (int s = 0; s < n && cross(e, p[(t + 1) % n] - p[t]) > 0; ++s)
            t = (t + 1) % n;
        for (int s = 0; s < n && dot(e, p[(r + 1) % n] - p[r]) > 0; ++s)
            r = (r + 1) % n;
        if (i == 0) l = t; // 首边从顶指针起找左极值，避免卡在底边起点
        for (int s = 0; s < n && dot(e, p[(l + 1) % n] - p[l]) < 0; ++s)
            l = (l + 1) % n;
        ld h = max(0.0L, cross(e, p[t] - p[i]) / elen);
        ld w = max(0.0L, dot(e, p[r] - p[l]) / elen);
        area = min(area, w * h);
        perim = min(perim, 2 * (w + h));
    }
    return {area, perim};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
