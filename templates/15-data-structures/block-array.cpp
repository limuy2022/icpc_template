#include <bits/stdc++.h>
using namespace std;
// 分块（区间加 + 区间查询小于 v 的个数，1-based）
constexpr int BLK_N = 100005, BLK_M = 400;
int blk_n, blk_B, blk_nb, blk_L[BLK_M], blk_R[BLK_M], blk_id[BLK_N];
long long blk_a[BLK_N], blk_tag[BLK_M];
vector<long long> blk_s[BLK_M];
void blk_rebuild(int b) {
    blk_s[b].assign(blk_a + blk_L[b], blk_a + blk_R[b] + 1);
    sort(blk_s[b].begin(), blk_s[b].end());
}
void blk_init(int n, const long long* a) {
    blk_n = n, blk_B = max(1, (int)sqrt(n)), blk_nb = (n + blk_B - 1) / blk_B;
    copy(a + 1, a + n + 1, blk_a + 1);
    for (int b = 0; b < blk_nb; ++b) {
        blk_L[b] = b * blk_B + 1, blk_R[b] = min(n, (b + 1) * blk_B);
        blk_tag[b] = 0;
        for (int i = blk_L[b]; i <= blk_R[b]; ++i) blk_id[i] = b;
        blk_rebuild(b);
    }
}
void blk_add(int l, int r, long long v) {
    int bl = blk_id[l], br = blk_id[r];
    if (bl == br) {
        for (int i = l; i <= r; ++i) blk_a[i] += v;
        return blk_rebuild(bl);
    }
    for (int i = l; i <= blk_R[bl]; ++i) blk_a[i] += v;
    blk_rebuild(bl);
    for (int b = bl + 1; b < br; ++b) blk_tag[b] += v;
    for (int i = blk_L[br]; i <= r; ++i) blk_a[i] += v;
    blk_rebuild(br);
}
int blk_count_less(int l, int r, long long v) {
    int bl = blk_id[l], br = blk_id[r], ans = 0;
    if (bl == br) {
        for (int i = l; i <= r; ++i) ans += (blk_a[i] + blk_tag[bl] < v);
        return ans;
    }
    for (int i = l; i <= blk_R[bl]; ++i) ans += (blk_a[i] + blk_tag[bl] < v);
    for (int b = bl + 1; b < br; ++b)
        ans += (int)(lower_bound(blk_s[b].begin(), blk_s[b].end(), v - blk_tag[b]) -
                     blk_s[b].begin());
    for (int i = blk_L[br]; i <= r; ++i) ans += (blk_a[i] + blk_tag[br] < v);
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
