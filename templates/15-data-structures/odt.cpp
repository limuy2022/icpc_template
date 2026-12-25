#include <bits/stdc++.h>
using namespace std;
namespace ODT {
// 珂朵莉树（颜色段均摊 ODT，随机数据下均摊 O(log n)）
struct ODTNode {
    int l, r;
    mutable long long v;
    bool operator<(const ODTNode& o) const { return l < o.l; }
};
set<ODTNode> s;
void init(const vector<long long>& a) { // 1-based
    s.clear();
    for (int i = 1; i < (int)a.size(); ++i) s.insert({i, i, a[i]});
}
auto split(int pos) {
    auto it = s.lower_bound({pos, 0, 0});
    if (it != s.end() && it->l == pos) return it;
    if (it == s.begin()) return s.end();
    --it;
    if (it->r < pos) return s.end();
    int l = it->l, r = it->r;
    long long v = it->v;
    s.erase(it), s.insert({l, pos - 1, v});
    return s.insert({pos, r, v}).first;
}
void assign(int l, int r, long long v) {
    // 先切右端再切左端，否则同段内第二次切分会让左迭代器失效。
    auto itr = split(r + 1), itl = split(l);
    s.erase(itl, itr), s.insert({l, r, v});
}
void add(int l, int r, long long v) {
    auto itr = split(r + 1), itl = split(l);
    for (; itl != itr; ++itl) itl->v += v;
}
long long kth(int l, int r, int k) {
    if (k <= 0) return -1;
    auto itr = split(r + 1), itl = split(l);
    vector<pair<long long, int>> segs;
    for (; itl != itr; ++itl) segs.push_back({itl->v, itl->r - itl->l + 1});
    sort(segs.begin(), segs.end());
    for (auto [v, len] : segs) {
        if (k <= len) return v;
        k -= len;
    }
    return -1;
}
} // namespace ODT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
