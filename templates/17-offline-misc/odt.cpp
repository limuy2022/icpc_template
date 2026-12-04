#include <bits/stdc++.h>
using namespace std;
// 珂朵莉树（颜色段均摊 ODT，随机数据下均摊 O(log n)）
struct ODTNode {
    int l, r;
    mutable long long v;
    bool operator<(const ODTNode& o) const { return l < o.l; }
};
set<ODTNode> odt_s;
void odt_init(const vector<long long>& a) { // 1-based
    odt_s.clear();
    for (int i = 1; i < (int)a.size(); ++i) odt_s.insert({i, i, a[i]});
}
auto odt_split(int pos) {
    auto it = odt_s.lower_bound({pos, 0, 0});
    if (it != odt_s.end() && it->l == pos) return it;
    --it;
    int l = it->l, r = it->r;
    long long v = it->v;
    odt_s.erase(it), odt_s.insert({l, pos - 1, v});
    return odt_s.insert({pos, r, v}).first;
}
void odt_assign(int l, int r, long long v) {
    auto itr = odt_split(r + 1), itl = odt_split(l);
    odt_s.erase(itl, itr), odt_s.insert({l, r, v});
}
void odt_add(int l, int r, long long v) {
    auto itr = odt_split(r + 1), itl = odt_split(l);
    for (; itl != itr; ++itl) itl->v += v;
}
long long odt_kth(int l, int r, int k) {
    auto itr = odt_split(r + 1), itl = odt_split(l);
    vector<pair<long long, int>> segs;
    for (; itl != itr; ++itl) segs.push_back({itl->v, itl->r - itl->l + 1});
    sort(segs.begin(), segs.end());
    for (auto [v, len] : segs) {
        if (k <= len) return v;
        k -= len;
    }
    return -1;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
