#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 纯整数二维几何（ll 坐标 + i128 乘积，零浮点误差）
namespace IntGeo {
struct Pt {
    ll x, y;
    Pt operator+(Pt p) const { return {x + p.x, y + p.y}; }
    Pt operator-(Pt p) const { return {x - p.x, y - p.y}; }
    bool operator==(Pt p) const { return x == p.x && y == p.y; }
    bool operator<(Pt p) const { return x != p.x ? x < p.x : y < p.y; }
};
i128 dot(Pt a, Pt b) {
    return i128(a.x) * b.x + i128(a.y) * b.y;
}
i128 cross(Pt a, Pt b) {
    return i128(a.x) * b.y - i128(a.y) * b.x;
}
// 三点版先提升 i128 再相减，坐标绝对值在 4.5e18 内均不溢出 ll/i128。
i128 cross(Pt a, Pt b, Pt c) {
    return (i128(b.x) - a.x) * (i128(c.y) - a.y) -
           (i128(b.y) - a.y) * (i128(c.x) - a.x);
}
i128 norm2(Pt a) {
    return dot(a, a);
}
int sgn128(i128 x) {
    return (x > 0) - (x < 0);
}
bool polar_cmp(Pt a, Pt b) {
    auto h = [](Pt p) { return p.y < 0 || (p.y == 0 && p.x < 0); };
    if (h(a) != h(b)) return h(a) < h(b);
    i128 c = cross(a, b);
    return c != 0 ? c > 0 : norm2(a) < norm2(b);
}
bool on_seg(Pt p, Pt a, Pt b) {
    return cross(a, b, p) == 0 && (i128(p.x) - a.x) * (i128(p.x) - b.x) +
                                          (i128(p.y) - a.y) * (i128(p.y) - b.y) <=
                                      0;
}
bool seg_inter(Pt a, Pt b, Pt c, Pt d) {
    int x = sgn128(cross(a, b, c)), y = sgn128(cross(a, b, d));
    int z = sgn128(cross(c, d, a)), w = sgn128(cross(c, d, b));
    if (x * y < 0 && z * w < 0) return true;
    return on_seg(a, c, d) || on_seg(b, c, d) || on_seg(c, a, b) || on_seg(d, a, b);
}
vector<Pt> int_convex_hull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = (int)p.size();
    if (n <= 1) return p;
    vector<Pt> h;
    for (int i = 0; i < n; ++i) {
        while (h.size() >= 2 && cross(h[h.size() - 2], h.back(), p[i]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    int t = (int)h.size() + 1;
    for (int i = n - 2; i >= 0; --i) {
        while ((int)h.size() >= t && cross(h[h.size() - 2], h.back(), p[i]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    return h;
}
} // namespace IntGeo
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
