#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
ld closest_pair2_sweep(vector<Point> p) {
    if (p.size() < 2) return numeric_limits<ld>::infinity();
    sort(p.begin(), p.end(), lex_less);
    ld best = numeric_limits<ld>::infinity(), d = best;
    set<pair<ld, int>> s; // 按 (y, id) 存窗内点，带下标兼容重合点
    for (int i = 0, l = 0; i < (int)p.size(); ++i) {
        while (l < i && (p[i].x - p[l].x) * (p[i].x - p[l].x) >= best)
            s.erase({p[l].y, l}), ++l;
        // 窗内任意两点距离 >= d，纵距 <= d 的候选项仅常数个。
        for (auto it = s.lower_bound({p[i].y - d, -1});
             it != s.end() && it->first <= p[i].y + d; ++it) {
            ld cur = norm2(p[i] - p[it->second]);
            if (cur < best) best = cur, d = sqrtl(best);
        }
        if (best == 0) return 0;
        s.insert({p[i].y, i});
    }
    return best;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
