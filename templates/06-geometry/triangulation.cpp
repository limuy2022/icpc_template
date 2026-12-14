#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// 简单多边形耳切法三角剖分（输入逆时针简单多边形 p，O(n^2)，返回 n-2 个三角形顶点下标）
bool pt_in_tri(Point p, Point a, Point b, Point c) {
    return sgn(cross(b - a, p - a)) >= 0 && sgn(cross(c - b, p - b)) >= 0 &&
           sgn(cross(a - c, p - c)) >= 0;
}
vector<array<int, 3>> ear_clip_triangulate(const vector<Point>& p) {
    int n = (int)p.size();
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    vector<array<int, 3>> tris;
    while ((int)idx.size() > 3) {
        int m = (int)idx.size(), cut = -1;
        for (int i = 0; i < m; ++i) {
            int a = idx[(i + m - 1) % m], b = idx[i], c = idx[(i + 1) % m];
            // 逆时针多边形只剪凸角，还要排除三角形内含其他顶点的情形。
            if (sgn(cross(p[b] - p[a], p[c] - p[b])) <= 0) continue;
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                int d = idx[j];
                if (d != a && d != b && d != c && pt_in_tri(p[d], p[a], p[b], p[c])) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                tris.push_back({a, b, c}), cut = i;
                break;
            }
        }
        if (cut == -1) break;
        idx.erase(idx.begin() + cut);
    }
    if (idx.size() == 3) tris.push_back({idx[0], idx[1], idx[2]});
    return tris;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
