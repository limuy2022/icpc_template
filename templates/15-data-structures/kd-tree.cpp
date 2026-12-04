#include <bits/stdc++.h>
using namespace std;
// 2D K-D Tree（静态建树、矩形点权求和、平面最近欧氏距离平方）
constexpr int KDT_N = 100005;
struct KDPt {
    long long x, y, w;
};
KDPt kdt_p[KDT_N];
long long kdt_xl[KDT_N], kdt_xh[KDT_N], kdt_yl[KDT_N], kdt_yh[KDT_N], kdt_sum[KDT_N];
int kdt_ls[KDT_N], kdt_rs[KDT_N], kdt_rt, kdt_tot;
void kdt_up(int u) {
    kdt_xl[u] = kdt_xh[u] = kdt_p[u].x, kdt_yl[u] = kdt_yh[u] = kdt_p[u].y;
    kdt_sum[u] = kdt_p[u].w;
    for (int c : {kdt_ls[u], kdt_rs[u]}) {
        if (!c) continue;
        kdt_xl[u] = min(kdt_xl[u], kdt_xl[c]), kdt_xh[u] = max(kdt_xh[u], kdt_xh[c]);
        kdt_yl[u] = min(kdt_yl[u], kdt_yl[c]), kdt_yh[u] = max(kdt_yh[u], kdt_yh[c]);
        kdt_sum[u] += kdt_sum[c];
    }
}
int kdt_build(vector<KDPt>& pts, int l, int r, int dep) {
    if (l > r) return 0;
    int mid = (l + r) >> 1;
    nth_element(
        pts.begin() + l, pts.begin() + mid, pts.begin() + r + 1,
        [&](const KDPt& a, const KDPt& b) { return dep & 1 ? a.y < b.y : a.x < b.x; });
    int u = ++kdt_tot;
    kdt_p[u] = pts[mid];
    kdt_ls[u] = kdt_build(pts, l, mid - 1, dep + 1);
    kdt_rs[u] = kdt_build(pts, mid + 1, r, dep + 1);
    return kdt_up(u), u;
}
void kdt_init(vector<KDPt> pts) {
    kdt_tot = 0, kdt_rt = kdt_build(pts, 0, (int)pts.size() - 1, 0);
}
long long kdt_rect_sum(int u, long long qxl, long long qxh, long long qyl,
                       long long qyh) {
    if (!u || kdt_xh[u] < qxl || kdt_xl[u] > qxh || kdt_yh[u] < qyl || kdt_yl[u] > qyh)
        return 0;
    if (qxl <= kdt_xl[u] && kdt_xh[u] <= qxh && qyl <= kdt_yl[u] && kdt_yh[u] <= qyh)
        return kdt_sum[u];
    long long r = (qxl <= kdt_p[u].x && kdt_p[u].x <= qxh && qyl <= kdt_p[u].y &&
                   kdt_p[u].y <= qyh)
                      ? kdt_p[u].w
                      : 0;
    return r + kdt_rect_sum(kdt_ls[u], qxl, qxh, qyl, qyh) +
           kdt_rect_sum(kdt_rs[u], qxl, qxh, qyl, qyh);
}
long long kdt_box_d2(int u, long long x, long long y) {
    long long dx = x < kdt_xl[u] ? kdt_xl[u] - x : (x > kdt_xh[u] ? x - kdt_xh[u] : 0);
    long long dy = y < kdt_yl[u] ? kdt_yl[u] - y : (y > kdt_yh[u] ? y - kdt_yh[u] : 0);
    return dx * dx + dy * dy;
}
void kdt_near(int u, long long x, long long y, long long& best) {
    if (!u) return;
    long long dx = kdt_p[u].x - x, dy = kdt_p[u].y - y;
    best = min(best, dx * dx + dy * dy);
    long long dl = kdt_ls[u] ? kdt_box_d2(kdt_ls[u], x, y) : LLONG_MAX;
    long long dr = kdt_rs[u] ? kdt_box_d2(kdt_rs[u], x, y) : LLONG_MAX;
    if (dl < dr) {
        if (dl < best) kdt_near(kdt_ls[u], x, y, best);
        if (dr < best) kdt_near(kdt_rs[u], x, y, best);
    } else {
        if (dr < best) kdt_near(kdt_rs[u], x, y, best);
        if (dl < best) kdt_near(kdt_ls[u], x, y, best);
    }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
