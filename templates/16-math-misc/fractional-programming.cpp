#include <bits/stdc++.h>
using namespace std;
// 0/1 分数规划：从 n 个物品选恰好 k 个最大化 sum(a_i) / sum(b_i)（b_i > 0）
double frac_programming_k(const vector<double>& a, const vector<double>& b, int k) {
    int n = (int)a.size();
    double l = 0, r = 1e9;
    constexpr int FRAC_N = 200005;
    static double d[FRAC_N];
    for (int it = 0; it < 60; ++it) {
        double mid = 0.5 * (l + r);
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
