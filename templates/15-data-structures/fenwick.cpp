#include <bits/stdc++.h>
using namespace std;
namespace BIT {
constexpr int BIT_N = 200005;
long long tr[BIT_N];
int N;
void init(int n) {
    N = n;
    fill_n(tr + 1, n, 0);
}
void add(int i, long long v) {
    for (; i <= N; i += i & -i) tr[i] += v;
}
long long sum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += tr[i];
    return s;
}
// 权值树状数组（非负权）上倍增：找最小下标 pos 使前缀和 >= k
int kth(long long k) {
    int pos = 0;
    for (int pw = 1 << 18; pw; pw >>= 1)
        if (pos + pw <= N && tr[pos + pw] < k) k -= tr[pos += pw];
    return pos + 1;
}
} // namespace BIT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
