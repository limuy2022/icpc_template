#include <bits/stdc++.h>
using namespace std;
constexpr int BIT_N = 200005;
long long bit_tr[BIT_N];
int bit_n;
void bit_init(int n) {
    bit_n = n;
    fill_n(bit_tr + 1, n, 0);
}
void bit_add(int i, long long v) {
    for (; i <= bit_n; i += i & -i) bit_tr[i] += v;
}
long long bit_sum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit_tr[i];
    return s;
}
// 权值树状数组（非负权）上倍增：找最小下标 pos 使前缀和 >= k
int bit_kth(long long k) {
    int pos = 0;
    for (int pw = 1 << 18; pw; pw >>= 1)
        if (pos + pw <= bit_n && bit_tr[pos + pw] < k) k -= bit_tr[pos += pw];
    return pos + 1;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
