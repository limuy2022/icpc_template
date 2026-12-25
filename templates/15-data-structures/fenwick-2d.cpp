#include <bits/stdc++.h>
using namespace std;
namespace BIT2 {
constexpr int BIT2_N = 1005, BIT2_M = 1005;
int n, m;
long long tr[BIT2_N][BIT2_M];
void init(int h, int w) {
    n = h, m = w;
    // 每行只清本次会访问的列，多测开销随实际矩形大小变化。
    for (int i = 1; i <= n; ++i) fill_n(tr[i] + 1, m, 0);
}
void add(int x, int y, long long v) {
    // 每一维都走向覆盖当前位置的更大区间。
    for (int i = x; i <= n; i += i & -i)
        for (int j = y; j <= m; j += j & -j) tr[i][j] += v;
}
long long sum(int x, int y) {
    long long s = 0;
    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j) s += tr[i][j];
    return s;
}
long long rect(int a, int b, int c, int d) {
    if (a > c || b > d) return 0;
    // 两条多减的前缀相交，左上角要补回来。
    return sum(c, d) - sum(a - 1, d) - sum(c, b - 1) + sum(a - 1, b - 1);
}
} // namespace BIT2
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
