#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
// 简单多边形耳切法三角剖分（输入逆时针简单多边形 p，O(n^2)，返回三角形下标）
vector<array<int, 3>> ear_clip_triangulate(const vector<Point>& p) {
    int n = (int)p.size(), rem = n, cur = 0;
    if (n < 3) return {};
    vector<int> prv(n), nxt(n), ear(n);
    for (int i = 0; i < n; ++i) prv[i] = (i + n - 1) % n, nxt[i] = (i + 1) % n;
    auto is_ear = [&](int b) {
        int a = prv[b], c = nxt[b];
        if (cross(p[b] - p[a], p[c] - p[b]) <= 0) return 0;
        for (int d = nxt[c]; d != a; d = nxt[d])
            if (cross(p[b] - p[a], p[d] - p[a]) >= 0 &&
                cross(p[c] - p[b], p[d] - p[b]) >= 0 &&
                cross(p[a] - p[c], p[d] - p[c]) >= 0)
                return 0;
        return 1;
    };
    for (int i = 0; i < n; ++i) ear[i] = is_ear(i);
    vector<array<int, 3>> tris;
    // 每次剪耳仅影响相邻两点，局部重判 ear[a], ear[c] 保持 O(n^2)。
    while (rem > 3) {
        int b = cur;
        for (int s = 0; s < rem && !ear[b]; ++s) b = nxt[b];
        if (!ear[b]) break;
        int a = prv[b], c = nxt[b];
        tris.push_back({a, b, c}), nxt[a] = c, prv[c] = a, --rem, cur = c;
        ear[a] = is_ear(a), ear[c] = is_ear(c);
    }
    if (rem == 3 && cross(p[nxt[cur]] - p[cur], p[nxt[nxt[cur]]] - p[nxt[cur]]) > 0)
        tris.push_back({cur, nxt[cur], nxt[nxt[cur]]});
    return tris;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
