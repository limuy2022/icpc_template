#include <bits/stdc++.h>
using namespace std;
// 1) 带修改莫队（单点改颜色 + 区间不同颜色数，O(n^(5/3))，1-based）
struct ModMoQuery {
    int l, r, t, id;
};
vector<int> mo_modifiable(vector<int> a, vector<ModMoQuery> qs,
                          vector<pair<int, int>> mods, int max_val) {
    int n = (int)a.size() - 1, B = max(1, (int)cbrt(1.0 * n * n));
    sort(qs.begin(), qs.end(), [&](const ModMoQuery& x, const ModMoQuery& y) {
        if (x.l / B != y.l / B) return x.l / B < y.l / B;
        if (x.r / B != y.r / B) return x.r / B < y.r / B;
        return x.t < y.t;
    });
    constexpr int MO_V = 200005;
    static int cnt[MO_V];
    fill_n(cnt, max_val + 1, 0);
    vector<int> ans(qs.size());
    int cur = 0, L = 1, R = 0, T = 0;
    auto add = [&](int v) { cur += (++cnt[v] == 1); };
    auto del = [&](int v) { cur -= (--cnt[v] == 0); };
    for (auto [l, r, t, id] : qs) {
        while (L > l) add(a[--L]);
        while (R < r) add(a[++R]);
        while (L < l) del(a[L++]);
        while (R > r) del(a[R--]);
        // 修改记录与当前值交换，倒退时再交换一次即可还原。
        while (T < t) {
            auto& [p, v] = mods[T++];
            if (L <= p && p <= R) del(a[p]), add(v);
            swap(a[p], v);
        }
        while (T > t) {
            auto& [p, v] = mods[--T];
            if (L <= p && p <= R) del(a[p]), add(v);
            swap(a[p], v);
        }
        ans[id] = cur;
    }
    return ans;
}
// 2) 回滚莫队（只增不减：查询区间最大出现次数，O(n sqrt(q))，1-based）
vector<int> mo_rollback_mode(const vector<int>& a, vector<array<int, 3>> qs,
                             int max_val) {
    int n = (int)a.size() - 1, B = max(1, (int)sqrt(n));
    sort(qs.begin(), qs.end(), [&](const auto& x, const auto& y) {
        if (x[0] / B != y[0] / B) return x[0] / B < y[0] / B;
        return x[1] < y[1];
    });
    constexpr int MO_V = 200005;
    static int cnt[MO_V];
    for (int i = 1; i <= n; ++i) cnt[a[i]] = 0;
    vector<int> ans(qs.size());
    int last_blk = -1, R = 0, cur = 0;
    for (auto [l, r, id] : qs) {
        int bl = l / B;
        if (bl != last_blk) {
            // 切块只清上一块实际扩展过的右段，避免按值域清空退化。
            if (last_blk != -1)
                for (int i = (last_blk + 1) * B; i <= R; ++i) cnt[a[i]] = 0;
            last_blk = bl, R = (bl + 1) * B - 1, cur = 0;
        }
        if (r / B == bl) {
            int mx = 0;
            for (int i = l; i <= r; ++i) mx = max(mx, ++cnt[a[i]]);
            for (int i = l; i <= r; ++i) --cnt[a[i]];
            ans[id] = mx;
            continue;
        }
        int blk_r = (bl + 1) * B - 1;
        // 右端只增不减，左边零散段临时加入，答完只撤销临时贡献。
        while (R < r) cur = max(cur, ++cnt[a[++R]]);
        int snap = cur;
        for (int i = blk_r; i >= l; --i) cur = max(cur, ++cnt[a[i]]);
        ans[id] = cur;
        for (int i = blk_r; i >= l; --i) --cnt[a[i]];
        cur = snap;
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
