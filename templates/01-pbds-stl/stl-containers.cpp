#include <bits/stdc++.h>
using namespace std;

int main() { // PDF: body
    // multiset: erase(it) 删单个，erase(val) 删全部；set/map 用成员 lower_bound
    multiset<int> ms = {1, 2, 2, 3};
    // erase(it) 只删一个，erase(2) 会删光所有 2。
    if (auto it = ms.find(2); it != ms.end()) ms.erase(it);
    auto lb = ms.lower_bound(2);
    int pre = lb != ms.begin() ? *prev(lb) : -1;
    priority_queue<int, vector<int>, greater<int>> pq; // 小根堆
    pq.push(5), pq.push(2);
    // bitset 常用操作（大小须编译期常量）
    bitset<64> b("010110"), c; // 低位在右：第 1, 2, 4 位为 1
    b.set(0), b.reset(2), b.flip(4), c.set(); // 全置 1
    int ones = b.count(); // 1 的个数
    bool has1 = b.any(), all0 = b.none();
    unsigned long long val = (b & c).to_ullong(); // 超 64 位会抛异常
    b <<= 2; // 支持 & | ^ ~ << >>
    int sum = pre + ones + has1 + all0 + (int)val;
    // GNU 扩展：O(N/w + popcount) 遍历所有为 1 的下标
    for (int i = b._Find_first(); i < 64; i = b._Find_next(i)) sum += i;
    if (sum < 0) return 1;
}
