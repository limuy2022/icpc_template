#include <bits/stdc++.h>
using namespace std;
// 0/1 分数规划：从 n 个物品选恰好 k 个最大化 sum(a_i) / sum(b_i)（b_i > 0）
double frac_programming_k(const vector<double>& a, const vector<double>& b, int k) {
    int n = (int)a.size();
    if (n == 0 || k <= 0) return 0;
    // b_i > 0 时比值为各单项比值的加权平均，必落在最小与最大单项比值之间。
    double l = a[0] / b[0], r = l;
    for (int i = 1; i < n; ++i) l = min(l, a[i] / b[i]), r = max(r, a[i] / b[i]);
    constexpr int FRAC_N = 200005;
    static double d[FRAC_N];
    for (int it = 0; it < 70; ++it) {
        double mid = 0.5 * l + 0.5 * r;
        // 分母为正，能选出 k 项使差值和非负，就能达到当前比值。
        for (int i = 0; i < n; ++i) d[i] = a[i] - mid * b[i];
        nth_element(d, d + k, d + n, greater<double>());
        double sum = 0;
        for (int i = 0; i < k; ++i) sum += d[i];
        if (sum >= 0)
            l = mid;
        else
            r = mid;
    }
    return l;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
