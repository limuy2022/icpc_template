#include <bits/stdc++.h>
using namespace std;
namespace CAT {
// 猫树（静态 O(1) 区间结合律查询，此处以区间和为例，0-based）
constexpr int CAT_LG = 18, CAT_N = 1 << CAT_LG;
long long t[CAT_LG][CAT_N];
long long op(long long a, long long b) {
    return a + b;
}
void build(const long long* a, int n) {
    int m = 1, lg = 1;
    while (m < n) m <<= 1, ++lg;
    for (int k = 0; k < lg; ++k) {
        int len = 1 << k;
        for (int mid = len; mid < m; mid += len << 1) {
            if (mid - 1 < n) t[k][mid - 1] = a[mid - 1];
            for (int i = mid - 2; i >= mid - len; --i)
                if (i < n) t[k][i] = op(a[i], t[k][i + 1]);
            if (mid < n) t[k][mid] = a[mid];
            for (int i = mid + 1; i < mid + len && i < n; ++i)
                t[k][i] = op(t[k][i - 1], a[i]);
        }
    }
    for (int i = 0; i < n; ++i) t[0][i] = a[i];
}
long long query(int l, int r) { // 闭区间 [l, r]，0-based
    if (l == r) return t[0][l];
    // 最高不同位确定首次分开的层，左后缀接右前缀，次序不能反。
    int k = 31 - __builtin_clz(l ^ r);
    return op(t[k][l], t[k][r]);
}
} // namespace CAT
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
