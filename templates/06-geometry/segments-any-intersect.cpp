#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#include "segment.cpp"
#endif // PDF: endhide
// Shamos-Hoey 扫描线判 n 条线段是否存在交点，O(n log n)；无交返回 {-1, -1}
pair<int, int> any_segments_intersect(vector<pair<Point, Point>> segs) {
    int n = (int)segs.size();
    struct Ev {
        ld x, y;
        int tp, id; // tp=0 左端插入，tp=1 右端删除（同 x 先插后删以捕获共端点）
    };
    vector<Ev> ev;
    ev.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        if (lex_less(segs[i].second, segs[i].first))
            swap(segs[i].first, segs[i].second);
        ev.push_back({segs[i].first.x, segs[i].first.y, 0, i});
        ev.push_back({segs[i].second.x, segs[i].second.y, 1, i});
    }
    sort(ev.begin(), ev.end(), [](const Ev& a, const Ev& b) {
        if (a.x != b.x) return a.x < b.x;
        if (a.tp != b.tp) return a.tp < b.tp;
        return a.y != b.y ? a.y < b.y : a.id < b.id;
    });
    ld cur_x = 0;
    auto eval_y = [&](int i) {
        auto [a, b] = segs[i];
        // 仅精确竖直才定为 a.y，防止近竖直线段与精确事件序不一致而漏交。
        if (b.x == a.x) return a.y;
        return a.y + (b.y - a.y) * ((cur_x - a.x) / (b.x - a.x));
    };
    auto cmp = [&](int i, int j) {
        ld yi = eval_y(i), yj = eval_y(j);
        return yi != yj ? yi < yj : i < j; // 精确比较保证 set 严格弱序
    };
    set<int, decltype(cmp)> act(cmp);
    vector<decltype(act)::iterator> pos(n);
    auto hit = [&](int i, int j) {
        return segments_intersect(segs[i].first, segs[i].second, segs[j].first,
                                  segs[j].second);
    };
    for (auto [x, y, tp, id] : ev) {
        cur_x = x;
        if (tp == 0) {
            auto it = act.insert(id).first;
            pos[id] = it;
            if (next(it) != act.end() && hit(id, *next(it))) return {id, *next(it)};
            if (it != act.begin() && hit(id, *prev(it))) return {id, *prev(it)};
        } else {
            auto it = pos[id];
            // 删除后原上下相邻线段成为新邻居，检查它们是否相交。
            if (it != act.begin() && next(it) != act.end() && hit(*prev(it), *next(it)))
                return {*prev(it), *next(it)};
            act.erase(it);
        }
    }
    return {-1, -1};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
