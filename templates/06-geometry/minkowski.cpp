#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// Minkowski 和：两个逆时针凸多边形 A, B 的和（O(n + m)，返回逆时针凸包）
void reorder_ccw(vector<Point>& p) {
    int pos = 0;
    for (int i = 1; i < (int)p.size(); ++i)
        if (p[i].y < p[pos].y || (p[i].y == p[pos].y && p[i].x < p[pos].x)) pos = i;
    rotate(p.begin(), p.begin() + pos, p.end());
}
vector<Point> minkowski_sum(vector<Point> a, vector<Point> b) {
    if (a.empty() || b.empty()) return {};
    if (a.size() == 1 || b.size() == 1) {
        if (b.size() == 1) swap(a, b);
        for (auto& p : b) p = p + a[0];
        return b;
    }
    reorder_ccw(a), reorder_ccw(b);
    int n = (int)a.size(), m = (int)b.size(), i = 0, j = 0;
    vector<Point> ea(n), eb(m), res = {a[0] + b[0]};
    for (int k = 0; k < n; ++k) ea[k] = a[(k + 1) % n] - a[k];
    for (int k = 0; k < m; ++k) eb[k] = b[(k + 1) % m] - b[k];
    auto same_dir = [](Point u, Point v) {
        return dot(u, v) > 0 && fabsl(cross(u, v)) <= EPS * length(u) * length(v);
    };
    auto lt = [](Point u, Point v) {
        bool hu = u.y < 0 || (u.y == 0 && u.x < 0),
             hv = v.y < 0 || (v.y == 0 && v.x < 0);
        return hu != hv ? hu < hv : cross(u, v) > 0;
    };
    // 按完整极角序归并，仅同向（dot > 0）才合并边，防反向边抵消。
    while (i < n || j < m) {
        Point d = (i < n && j < m && same_dir(ea[i], eb[j]))
                      ? ea[i++] + eb[j++]
                      : (j == m || (i < n && lt(ea[i], eb[j])) ? ea[i++] : eb[j++]);
        res.push_back(res.back() + d);
    }
    if (res.size() > 1) res.pop_back();
    if (res.size() >= 3 && same_dir(res[0] - res.back(), res[1] - res[0]))
        res.erase(res.begin());
    if (res.size() >= 3 &&
        same_dir(res.back() - res[res.size() - 2], res[0] - res.back()))
        res.pop_back();
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
