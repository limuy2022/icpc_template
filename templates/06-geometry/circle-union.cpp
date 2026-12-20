#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "minimum-enclosing-circle.cpp"
#endif // PDF: endhide
// 多圆面积并（格林公式 + 弧区间扫描，O(n^2 log n)）
ld circle_union_area(const vector<Circle>& raw) {
    vector<Circle> c;
    // 剔除零半径圆与被其他圆完全包含（含重合）的冗余圆。
    for (int i = 0; i < (int)raw.size(); ++i) {
        if (sgn(raw[i].r) <= 0) continue;
        bool drop = false;
        for (int j = 0; j < (int)raw.size(); ++j) {
            if (i == j || sgn(raw[j].r) <= 0) continue;
            ld d = length(raw[i].o - raw[j].o);
            if (sgn(d + raw[i].r - raw[j].r) <= 0 &&
                (sgn(raw[i].r - raw[j].r) < 0 || j < i)) {
                drop = true;
                break;
            }
        }
        if (!drop) c.push_back(raw[i]);
    }
    int n = (int)c.size();
    ld ans = 0, tau = 2 * PI;
    auto arc_int = [](Circle a, ld l, ld r) {
        // 格林公式 0.5 * \int (x dy - y dx) 在圆弧 [l, r] 上的原函数差。
        return 0.5L * (a.r * a.r * (r - l) + a.r * a.o.x * (sinl(r) - sinl(l)) -
                       a.r * a.o.y * (cosl(r) - cosl(l)));
    };
    vector<pair<ld, ld>> segs;
    for (int i = 0; i < n; ++i) {
        segs.clear();
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            Point v = c[j].o - c[i].o;
            ld d = length(v);
            if (sgn(d - (c[i].r + c[j].r)) >= 0) continue;
            ld base = atan2l(v.y, v.x);
            ld da = acosl(
                clamp((d * d + c[i].r * c[i].r - c[j].r * c[j].r) / (2 * d * c[i].r),
                      -1.0L, 1.0L));
            ld l = base - da, r = base + da;
            if (l < 0) l += tau, r += tau;
            if (r > tau)
                segs.push_back({l, tau}), segs.push_back({0, r - tau});
            else
                segs.push_back({l, r});
        }
        sort(segs.begin(), segs.end());
        ld cur = 0;
        for (auto [l, r] : segs) {
            if (l > cur) ans += arc_int(c[i], cur, l);
            cur = max(cur, r);
        }
        if (cur < tau) ans += arc_int(c[i], cur, tau);
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
