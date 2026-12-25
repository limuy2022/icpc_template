#include <bits/stdc++.h>
using namespace std;
namespace KDT {
// 2D K-D Tree（静态建树、矩形点权求和、平面最近欧氏距离平方）
constexpr int KDT_N = 100005;
struct KDPt {
    long long x, y, w;
};
KDPt p[KDT_N];
long long xl[KDT_N], xh[KDT_N], yl[KDT_N], yh[KDT_N], sum[KDT_N];
int ls[KDT_N], rs[KDT_N], rt, tot;
void up(int u) {
    xl[u] = xh[u] = p[u].x, yl[u] = yh[u] = p[u].y;
    sum[u] = p[u].w;
    for (int c : {ls[u], rs[u]}) {
        if (!c) continue;
        xl[u] = min(xl[u], xl[c]), xh[u] = max(xh[u], xh[c]);
        yl[u] = min(yl[u], yl[c]), yh[u] = max(yh[u], yh[c]);
        sum[u] += sum[c];
    }
}
int build(vector<KDPt>& pts, int l, int r, int dep) {
    if (l > r) return 0;
    int mid = (l + r) >> 1;
    nth_element(
        pts.begin() + l, pts.begin() + mid, pts.begin() + r + 1,
        [&](const KDPt& a, const KDPt& b) { return dep & 1 ? a.y < b.y : a.x < b.x; });
    int u = ++tot;
    p[u] = pts[mid];
    ls[u] = build(pts, l, mid - 1, dep + 1);
    rs[u] = build(pts, mid + 1, r, dep + 1);
    return up(u), u;
}
void init(vector<KDPt> pts) {
    tot = 0, rt = build(pts, 0, (int)pts.size() - 1, 0);
}
long long rect_sum(int u, long long qxl, long long qxh, long long qyl, long long qyh) {
    if (!u || xh[u] < qxl || xl[u] > qxh || yh[u] < qyl || yl[u] > qyh) return 0;
    if (qxl <= xl[u] && xh[u] <= qxh && qyl <= yl[u] && yh[u] <= qyh) return sum[u];
    long long r =
        (qxl <= p[u].x && p[u].x <= qxh && qyl <= p[u].y && p[u].y <= qyh) ? p[u].w : 0;
    return r + rect_sum(ls[u], qxl, qxh, qyl, qyh) +
           rect_sum(rs[u], qxl, qxh, qyl, qyh);
}
__int128_t box_d2(int u, long long x, long long y) {
    __int128_t dx =
        x < xl[u] ? (__int128_t)xl[u] - x : (x > xh[u] ? (__int128_t)x - xh[u] : 0);
    __int128_t dy =
        y < yl[u] ? (__int128_t)yl[u] - y : (y > yh[u] ? (__int128_t)y - yh[u] : 0);
    return dx * dx + dy * dy;
}
void near(int u, long long x, long long y, long long& best) {
    if (!u) return;
    __int128_t dx = (__int128_t)p[u].x - x, dy = (__int128_t)p[u].y - y;
    __int128_t d2 = dx * dx + dy * dy;
    if (d2 < best) best = (long long)d2;
    constexpr __int128_t INF128 = (__int128_t)1 << 125;
    __int128_t dl = ls[u] ? box_d2(ls[u], x, y) : INF128;
    __int128_t dr = rs[u] ? box_d2(rs[u], x, y) : INF128;
    // 先搜包围盒距离下界较小的一侧，用更新后的最优值剪掉另一侧。
    if (dl < dr) {
        if (dl < best) near(ls[u], x, y, best);
        if (dr < best) near(rs[u], x, y, best);
    } else {
        if (dr < best) near(rs[u], x, y, best);
        if (dl < best) near(ls[u], x, y, best);
    }
}
} // namespace KDT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
