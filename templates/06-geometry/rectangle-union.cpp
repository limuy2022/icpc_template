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
    vector<Event> events;
    vector<ll> ys;
    for (auto r : rectangles) {
        if (r.x1 == r.x2 || r.y1 == r.y2) continue;
        events.push_back({r.x1, r.y1, r.y2, 1});
        events.push_back({r.x2, r.y1, r.y2, -1});
        ys.push_back(r.y1);
        ys.push_back(r.y2);
    }
    if (events.empty()) return 0;
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    sort(events.begin(), events.end(), [](Event a, Event b) { return a.x < b.x; });
    int m = (int)ys.size() - 1;
    vector<int> cover(4 * m + 4);
    vector<i128> len(4 * m + 4);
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
    ll previous = events.front().x;
    size_t i = 0;
    // 先用旧覆盖长度乘横向位移，再一起处理同一横坐标的事件。
    while (i < events.size()) {
        ll x = events[i].x;
        area += ((i128)x - previous) * len[1];
        while (i < events.size() && events[i].x == x) {
            auto e = events[i++];
            int l = lower_bound(ys.begin(), ys.end(), e.lo) - ys.begin();
            int r = lower_bound(ys.begin(), ys.end(), e.hi) - ys.begin() - 1;
            update(update, 1, 0, m - 1, l, r, e.delta);
        }
        previous = x;
    }
    return area;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
