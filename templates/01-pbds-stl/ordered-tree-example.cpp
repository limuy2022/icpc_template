#include <bits/stdc++.h>
using namespace std;
#include "ordered-tree.cpp"

int main() { // PDF: body
    OrderedSet<int> s, hi;
    for (int x : {10, 20, 30, 40}) s.insert(x);
    int r = s.order_of_key(25); // count < 25: 2
    auto it = s.find_by_order(1); // 0-based 1st: 20
    if (it != s.end()) s.erase(it); // erase by iterator, O(log n)
    s.split(25, hi); // s: {10}, hi: {30, 40}
    s.join(hi); // disjoint key ranges required
    // multiset via (val, unique_id)
    // 用唯一编号区分相等元素，比较器仍须严格小于。
    OrderedSet<pair<int, int>> ms;
    int id = 0;
    for (int x : {10, 20, 20, 30}) ms.insert({x, id++});
    int cnt = ms.order_of_key({20, INT_MAX}) - ms.order_of_key({20, -1});
    auto p = ms.lower_bound({20, -1});
    if (p != ms.end() && p->first == 20) ms.erase(p);
    if (r + cnt < 0) return 1;
}
