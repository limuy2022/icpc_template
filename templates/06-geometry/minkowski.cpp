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
    reorder_ccw(a), reorder_ccw(b);
    int n = (int)a.size(), m = (int)b.size();
    vector<Point> ea(n), eb(m);
    for (int i = 0; i < n; ++i) ea[i] = a[(i + 1) % n] - a[i];
    for (int i = 0; i < m; ++i) eb[i] = b[(i + 1) % m] - b[i];
    vector<Point> res = {a[0] + b[0]};
    int i = 0, j = 0;
    // 两个凸包的边已按极角排列，像归并排序一样合并，同向则相加。
    while (i < n || j < m) {
        Point d;
        if (i == n)
            d = eb[j++];
        else if (j == m)
            d = ea[i++];
        else {
            int s = sgn(cross(ea[i], eb[j]));
            if (s > 0)
                d = ea[i++];
            else if (s < 0)
                d = eb[j++];
            else
                d = ea[i++] + eb[j++];
        }
        res.push_back(res.back() + d);
    }
    if (res.size() > 1) res.pop_back();
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
