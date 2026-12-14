#include <bits/stdc++.h>
using namespace std;
// 普通莫队（离线统计区间不同颜色个数，奇偶化排序降常数）
struct MoQuery {
    int l, r, id;
};
vector<int> mo_distinct(const vector<int>& a, vector<MoQuery> qs, int max_val) {
    int n = (int)a.size() - 1; // a 为 1-based: a[1..n]
    int B = max(1, (int)(n / max(1.0, sqrt((double)qs.size()))));
    sort(qs.begin(), qs.end(), [&](const MoQuery& x, const MoQuery& y) {
        int bx = x.l / B, by = y.l / B;
        if (bx != by) return bx < by;
        return (bx & 1) ? x.r > y.r : x.r < y.r;
    });
    constexpr int MO_V = 200005;
    static int cnt[MO_V];
    fill_n(cnt, max_val + 1, 0);
    vector<int> ans(qs.size());
    int cur = 0, L = 1, R = 0;
    auto add = [&](int i) { cur += (++cnt[a[i]] == 1); };
    auto del = [&](int i) { cur -= (--cnt[a[i]] == 0); };
    for (auto [l, r, id] : qs) {
        // 先扩后缩，即使新旧区间不相交也不会删除尚未加入的元素。
        while (L > l) add(--L);
        while (R < r) add(++R);
        while (L < l) del(L++);
        while (R > r) del(R--);
        ans[id] = cur;
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
