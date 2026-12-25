#include <bits/stdc++.h>
using namespace std;
namespace BLK {
// 分块（区间加 + 区间查询小于 v 的个数，1-based）
constexpr int BLK_N = 100005, BLK_M = 400;
int N, B, nb, L[BLK_M], R[BLK_M], id[BLK_N];
long long val[BLK_N], tag[BLK_M];
long long s[BLK_N];
void rebuild(int b) {
    copy(val + L[b], val + R[b] + 1, s + L[b]);
    sort(s + L[b], s + R[b] + 1);
}
void init(int n, const long long* a) {
    N = n, B = max(1, (int)sqrt(n)), nb = (n + B - 1) / B;
    copy(a + 1, a + n + 1, val + 1);
    for (int b = 0; b < nb; ++b) {
        L[b] = b * B + 1, R[b] = min(n, (b + 1) * B);
        tag[b] = 0;
        for (int i = L[b]; i <= R[b]; ++i) id[i] = b;
        rebuild(b);
    }
}
void add(int l, int r, long long v) {
    if (l > r) return;
    int bl = id[l], br = id[r];
    if (bl == br) {
        for (int i = l; i <= r; ++i) val[i] += v;
        return rebuild(bl);
    }
    for (int i = l; i <= R[bl]; ++i) val[i] += v;
    rebuild(bl);
    // 整块加只改 tag，块内有序表仍存未加标记的值。
    for (int b = bl + 1; b < br; ++b) tag[b] += v;
    for (int i = L[br]; i <= r; ++i) val[i] += v;
    rebuild(br);
}
int count_less(int l, int r, long long v) {
    if (l > r) return 0;
    int bl = id[l], br = id[r], ans = 0;
    if (bl == br) {
        for (int i = l; i <= r; ++i) ans += (val[i] + tag[bl] < v);
        return ans;
    }
    for (int i = l; i <= R[bl]; ++i) ans += (val[i] + tag[bl] < v);
    // 用 128 位比较 x + tag < v，避免 v - tag 边界溢出。
    for (int b = bl + 1; b < br; ++b)
        ans += (int)(lower_bound(s + L[b], s + R[b] + 1, v,
                                 [&](long long x, long long lim) {
                                     return (__int128_t)x + tag[b] < lim;
                                 }) -
                     (s + L[b]));
    for (int i = L[br]; i <= r; ++i) ans += (val[i] + tag[br] < v);
    return ans;
}
} // namespace BLK
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
