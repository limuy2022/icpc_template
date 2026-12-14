#include <bits/stdc++.h>
using namespace std;
#include "mutable-heap.cpp"

int main() { // PDF: body
    Heap q, b, moved;
    // 保存 push 返回的句柄，改键无需先在堆中搜索。
    auto h1 = q.push({10, 1});
    auto h2 = q.push({20, 2});
    q.modify(h2, {5, 2}); // decrease-key, amortized O(1)
    q.erase(h1); // erase by handle, O(log n)
    b.push({3, 3});
    q.join(b); // merge heaps, b becomes empty, O(1)
    q.split([](const Item& x) { return x.first >= 5; }, moved);
}
