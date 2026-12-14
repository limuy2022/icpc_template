#include <bits/stdc++.h>
using namespace std;
// CDQ 分治（三维偏序）：对每个元素求满足 a_j <= a_i, b_j <= b_i, c_j <= c_i 的 j 的个数（含自身减 1）
struct CDQItem {
    int a, b, c, w, ans;
};
vector<int> cdq_3d(const vector<array<int, 3>>& pts, int max_c) {
    int n = (int)pts.size();
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) { return pts[i] < pts[j]; });
    vector<CDQItem> items;
    vector<int> map_id(n);
    // 相同三元组合成一个带权点，避免分治把重复点拆到两侧。
    for (int idx : ord) {
        if (!items.empty() && items.back().a == pts[idx][0] &&
            items.back().b == pts[idx][1] && items.back().c == pts[idx][2]) {
            ++items.back().w;
        } else {
            items.push_back({pts[idx][0], pts[idx][1], pts[idx][2], 1, 0});
        }
        map_id[idx] = (int)items.size() - 1;
    }
    int m = (int)items.size();
    vector<int> bit(max_c + 2);
    auto add = [&](int x, int v) {
        for (; x <= max_c; x += x & -x) bit[x] += v;
    };
    auto sum = [&](int x) {
        int r = 0;
        for (; x > 0; x -= x & -x) r += bit[x];
        return r;
    };
    function<void(int, int)> solve = [&](int l, int r) {
        if (r - l <= 1) return;
        int mid = (l + r) >> 1;
        solve(l, mid), solve(mid, r);
        vector<CDQItem> tmp;
        tmp.reserve(r - l);
        int i = l, j = mid;
        // 第一维已排序，归并时按第二维加入左点，用树状数组查第三维前缀。
        while (i < mid && j < r) {
            if (items[i].b <= items[j].b) {
                add(items[i].c, items[i].w);
                tmp.push_back(items[i++]);
            } else {
                items[j].ans += sum(items[j].c);
                tmp.push_back(items[j++]);
            }
        }
        while (j < r) {
            items[j].ans += sum(items[j].c);
            tmp.push_back(items[j++]);
        }
        // 只撤销本轮加入的贡献，避免影响其他递归区间。
        for (int k = l; k < i; ++k) add(items[k].c, -items[k].w);
        while (i < mid) tmp.push_back(items[i++]);
        copy(tmp.begin(), tmp.end(), items.begin() + l);
    };
    solve(0, m);
    // 还原到原始下标（利用 map_id 前需按原坐标查表，或直接按去重后坐标映射）
    map<array<int, 3>, int> mp;
    for (auto& it : items) mp[{it.a, it.b, it.c}] = it.ans + it.w - 1;
    vector<int> res(n);
    for (int i = 0; i < n; ++i) res[i] = mp[pts[i]];
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
