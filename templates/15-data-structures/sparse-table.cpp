#include <bits/stdc++.h>
using namespace std;
namespace RMQ {
constexpr int ST_N = 200005, ST_K = 19;
int st[ST_K][ST_N];
void build(const int a[], int n) { // 1-based: a[1..n]
    for (int i = 1; i <= n; ++i) st[0][i] = a[i];
    for (int k = 1; (1 << k) <= n; ++k)
        for (int i = 1; i + (1 << k) - 1 <= n; ++i)
            st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
}
int query(int l, int r) { // 闭区间 [l, r] 最小值（改 max/gcd 通用）
    int k = 31 - __builtin_clz(r - l + 1);
    // 两段可重叠，因为重复取最小值不影响答案；不能直接改成求和。
    return min(st[k][l], st[k][r - (1 << k) + 1]);
}
} // namespace RMQ
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
