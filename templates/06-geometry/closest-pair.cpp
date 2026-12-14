#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "point.cpp"
#endif // PDF: endhide
ld closest_pair2(vector<Point> p) {
    if (p.size() < 2) return numeric_limits<ld>::infinity();
    sort(p.begin(), p.end(), lex_less);
    constexpr int CLOSE_N = 200005;
    static Point buffer[CLOSE_N]; // 归并写回后复用同一段空间存条带
    auto by_y = [](Point a, Point b) { return a.y != b.y ? a.y < b.y : a.x < b.x; };
    auto solve = [&](auto&& self, int l, int r) -> ld {
        if (r - l <= 3) {
            ld best = numeric_limits<ld>::infinity();
            for (int i = l; i < r; ++i)
                for (int j = l; j < i; ++j) best = min(best, norm2(p[i] - p[j]));
            sort(p.begin() + l, p.begin() + r, by_y);
            return best;
        }
        int mid = (l + r) / 2;
        ld middle_x = p[mid].x; // save before recursion
        ld best = min(self(self, l, mid), self(self, mid, r));
        // 子区间返回时已按 y 排序，归并后只需检查分界线附近的点。
        merge(p.begin() + l, p.begin() + mid, p.begin() + mid, p.begin() + r, buffer,
              by_y);
        copy_n(buffer, r - l, p.begin() + l);
        int cnt = 0;
        for (int i = l; i < r; ++i) {
            ld dx = p[i].x - middle_x;
            if (dx * dx >= best) continue;
            // 按 y 倒扫，纵距平方已不小于最优值时可直接停止。
            for (int j = cnt - 1; j >= 0; --j) {
                ld dy = p[i].y - buffer[j].y;
                if (dy * dy >= best) break;
                best = min(best, norm2(p[i] - buffer[j]));
            }
            buffer[cnt++] = p[i];
        }
        return best;
    };
    return solve(solve, 0, (int)p.size());
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
