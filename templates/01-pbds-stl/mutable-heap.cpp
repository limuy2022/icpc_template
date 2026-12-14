#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/priority_queue.hpp>
namespace pb = __gnu_pbds;
using Item = pair<long long, int>; // (dist, vertex)
// greater 使最小距离置顶，距离相同时按点号升序。
using Heap = pb::priority_queue<Item, greater<Item>, pb::pairing_heap_tag>;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
