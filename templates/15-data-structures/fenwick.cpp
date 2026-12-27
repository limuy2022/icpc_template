#include <bits/stdc++.h>
using namespace std;
namespace BIT {
// PDF: hide
constexpr int BIT_N = 200005;
long long tr[BIT_N];
int N;
void init(int n) {
    N = n;
    fill_n(tr + 1, n, 0);
}
void add(int i, long long v) {
    // 更新所有覆盖 i 的区间；i 必须从 1 开始，否则 lowbit 为 0。
    for (; i <= N; i += i & -i) tr[i] += v;
}
long long sum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += tr[i];
    return s;
}
// PDF: endhide
// 权值树状数组（非负权）上倍增：找最小下标 pos 使前缀和 >= k
int kth(long long k) {
    int pos = 0;
    // 频数须非负。倍增跳过前缀和仍小于 k 的整块，答案是下一位。
    for (int pw = 1 << __lg(max(1, N)); pw; pw >>= 1)
        if (pos + pw <= N && tr[pos + pw] < k) k -= tr[pos += pw];
    return pos + 1;
}
} // namespace BIT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
