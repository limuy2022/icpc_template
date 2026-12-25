#include <bits/stdc++.h>
using namespace std;
namespace M25 {
// Min_25 筛：求 sum_{i=1}^n f(i) mod P，示例 f(p^k) = p^k(p^k - 1)（O(n^(3/4)/log n)）
constexpr int M25_N = 200005;
constexpr long long M25_MOD = 1000000007, M25_INV2 = 500000004, M25_INV6 = 166666668;
long long N, w[M25_N * 2], g1[M25_N * 2], g2[M25_N * 2];
long long sp1[M25_N], sp2[M25_N];
int sq, pc, pr[M25_N], id1[M25_N], id2[M25_N], m;
bool np[M25_N];
int id(long long x) {
    return x <= sq ? id1[x] : id2[N / x];
}
long long S(long long x, int j) {
    if (pr[j] >= x) return 0;
    int k = id(x);
    // 先计大于第 j 个素数的素数贡献，再按最小质因子枚举合数。
    long long ans = ((g2[k] - g1[k]) - (sp2[j] - sp1[j])) % M25_MOD;
    if (ans < 0) ans += M25_MOD;
    for (int i = j + 1; i <= pc && 1LL * pr[i] * pr[i] <= x; ++i) {
        long long pe = pr[i];
        for (int e = 1;; ++e) {
            long long c = pe % M25_MOD;
            long long fv = c * ((c - 1 + M25_MOD) % M25_MOD) % M25_MOD;
            ans = (ans + fv * (S(x / pe, i) + (e > 1))) % M25_MOD;
            if (pe > x / pr[i]) break;
            pe *= pr[i];
        }
    }
    return ans;
}
long long min25_solve(long long n) {
    if (n <= 0) return 0;
    N = n, sq = (int)sqrt((long double)n), pc = m = 0;
    fill_n(np, sq + 1, false);
    for (int i = 2; i <= sq; ++i) {
        if (!np[i]) {
            pr[++pc] = i;
            sp1[pc] = (sp1[pc - 1] + i) % M25_MOD;
            sp2[pc] = (sp2[pc - 1] + 1LL * i * i) % M25_MOD;
        }
        for (int j = 1; j <= pc && i * pr[j] <= sq; ++j) {
            np[i * pr[j]] = true;
            if (i % pr[j] == 0) break;
        }
    }
    // 小整商用值定位，大整商用 N/v 定位，递归查询无需哈希。
    for (long long l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        long long v = n / l, vm = v % M25_MOD;
        w[++m] = v;
        if (v <= sq)
            id1[v] = m;
        else
            id2[n / v] = m;
        g1[m] = (vm * (vm + 1) % M25_MOD * M25_INV2 % M25_MOD - 1 + M25_MOD) % M25_MOD;
        g2[m] = (vm * (vm + 1) % M25_MOD * (2 * vm + 1) % M25_MOD * M25_INV6 % M25_MOD -
                 1 + M25_MOD) %
                M25_MOD;
    }
    for (int i = 1; i <= pc; ++i) {
        long long p = pr[i], p2 = p * p;
        // 按整商从大到小筛，减去最小质因子恰为当前素数的贡献。
        for (int j = 1; j <= m && w[j] >= p2; ++j) {
            int k = id(w[j] / p);
            g1[j] = (g1[j] - p * (g1[k] - sp1[i - 1] + M25_MOD) % M25_MOD + M25_MOD) %
                    M25_MOD;
            g2[j] = (g2[j] - p2 % M25_MOD * (g2[k] - sp2[i - 1] + M25_MOD) % M25_MOD +
                     M25_MOD) %
                    M25_MOD;
        }
    }
    return (S(n, 0) + 1) % M25_MOD;
}
} // namespace M25
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
