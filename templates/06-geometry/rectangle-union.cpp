#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
struct Rect {
    ll x1, y1, x2, y2;
};
i128 rectangle_union(const vector<Rect>& rectangles) {
    struct Event {
        ll x, lo, hi;
        int delta;
    };
    constexpr int RECT_N = 200005;
    static Event events[RECT_N * 2];
    static ll ys[RECT_N * 2];
    int n = 0;
    for (auto r : rectangles) {
        if (r.x1 >= r.x2 || r.y1 >= r.y2) continue;
        events[n] = {r.x1, r.y1, r.y2, 1}, ys[n++] = r.y1;
        events[n] = {r.x2, r.y1, r.y2, -1}, ys[n++] = r.y2;
    }
    if (!n) return 0;
    sort(ys, ys + n);
    int m = unique(ys, ys + n) - ys - 1;
    sort(events, events + n, [](Event a, Event b) { return a.x < b.x; });
    static int cover[RECT_N * 8];
    static i128 len[RECT_N * 8];
    fill_n(cover, 4 * m + 4, 0), fill_n(len, 4 * m + 4, 0);
    auto update = [&](auto&& self, int o, int l, int r, int ql, int qr,
                      int delta) -> void {
        if (ql <= l && r <= qr)
            cover[o] += delta;
        else {
            int mid = (l + r) / 2;
            if (ql <= mid) self(self, o * 2, l, mid, ql, qr, delta);
            if (qr > mid) self(self, o * 2 + 1, mid + 1, r, ql, qr, delta);
        }
        // 有整段覆盖就取实际坐标差，撤销至 0 才重新看子区间。
        if (cover[o])
            len[o] = (i128)ys[r + 1] - ys[l];
        else
            len[o] = l == r ? 0 : len[o * 2] + len[o * 2 + 1];
    };
    i128 area = 0;
    ll previous = events[0].x;
    int i = 0;
    // 先用旧覆盖长度乘横向位移，再一起处理同一横坐标的事件。
    while (i < n) {
        ll x = events[i].x;
        area += ((i128)x - previous) * len[1];
        while (i < n && events[i].x == x) {
            auto e = events[i++];
            int l = lower_bound(ys, ys + m + 1, e.lo) - ys;
            int r = lower_bound(ys, ys + m + 1, e.hi) - ys - 1;
            update(update, 1, 0, m - 1, l, r, e.delta);
        }
        previous = x;
    }
    return area;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
