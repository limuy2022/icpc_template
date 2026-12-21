#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
struct IPoint {
    ll x, y;
};
pair<i128, i128> lattice_polygon(const vector<IPoint>& p) {
    int n = (int)p.size();
    if (n < 3) return {0, 0}; // 仅适用于非退化简单格点多边形
    i128 area2 = 0, boundary = 0;
    for (int i = 0; i < n; ++i) {
        auto a = p[i], b = p[(i + 1) % n];
        area2 += (i128)a.x * b.y - (i128)a.y * b.x;
        // 先升 i128 再相减取绝对值，避免大坐标差溢出 ll；每条边只计一个端点。
        i128 dx = (i128)b.x - a.x, dy = (i128)b.y - a.y;
        boundary += std::__gcd(dx < 0 ? -dx : dx, dy < 0 ? -dy : dy);
    }
    if (area2 < 0) area2 = -area2;
    if (area2 == 0) return {0, 0};
    i128 interior = (area2 - boundary + 2) / 2;
    return {interior, boundary};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
