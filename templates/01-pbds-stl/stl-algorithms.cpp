#include <bits/stdc++.h>
using namespace std;

int main() { // PDF: body
    vector<int> a = {4, 2, 4, 1, 3, 5};
    sort(a.begin(), a.end()); // 升序；降序传 greater<int>()
    a.erase(unique(a.begin(), a.end()), a.end()); // 离散化去重: {1,2,3,4,5}
    auto lo = lower_bound(a.begin(), a.end(), 3); // 首个 >= 3
    auto hi = upper_bound(a.begin(), a.end(), 3); // 首个 > 3；个数 = hi - lo
    bool ok = binary_search(a.begin(), a.end(), 4);
    auto [mn, mx] = minmax_element(a.begin(), a.end());
    int min_v = *mn, max_v = *mx;
    int odds = count_if(a.begin(), a.end(), [](int x) { return x & 1; });
    // 只保证目标位置就位，两侧内部仍可能无序。
    nth_element(a.begin(), a.begin() + 2, a.end()); // O(n) 第 k 小就位
    partial_sort(a.begin(), a.begin() + 2, a.end()); // O(n log k) 前 k 小有序
    // 排列、旋转、删除、前缀和与差分
    vector<int> p(3), pre(3), diff(3);
    iota(p.begin(), p.end(), 1); // {1, 2, 3}
    int perms = 0;
    do {
        ++perms; // 枚举全排列（先升序）；逆序用 prev_permutation
    } while (next_permutation(p.begin(), p.end()));
    reverse(p.begin(), p.end());
    rotate(p.begin(), p.begin() + 1, p.end()); // 左旋 1 位
    p.erase(remove_if(p.begin(), p.end(), [](int x) { return x > 2; }), p.end());
    long long sum = accumulate(a.begin(), a.end(), 0LL); // 初值 0LL 防溢出
    partial_sum(a.begin(), a.begin() + 3, pre.begin()); // 前缀和
    adjacent_difference(pre.begin(), pre.end(), diff.begin()); // 差分还原
    // 判定、有序集合运算、原生堆
    bool pos = all_of(a.begin(), a.end(), [](int x) { return x > 0; });
    vector<int> x = {1, 2, 4}, y = {2, 3, 4}, out;
    set_intersection(x.begin(), x.end(), y.begin(), y.end(), back_inserter(out));
    make_heap(a.begin(), a.end()); // O(n) 建大根堆；pop_heap 将堆顶移到末尾
    pop_heap(a.begin(), a.end());
    a.pop_back();
    if (hi - lo != 1 || !ok || min_v != 1 || max_v != 5 || odds != 3 || perms != 6 ||
        sum != 15 || !pos || out.size() != 2)
        return 1;
}
