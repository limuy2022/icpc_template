#include <bits/stdc++.h>
using namespace std;
// Min_25 筛：求 sum_{i=1}^n f(i) mod P，示例 f(p^k) = p^k(p^k - 1)（O(n^(3/4)/log n)）
constexpr int M25_N = 200005;
constexpr long long M25_MOD = 1000000007, M25_INV2 = 500000004, M25_INV6 = 166666668;
long long m25_n, m25_w[M25_N * 2], m25_g1[M25_N * 2], m25_g2[M25_N * 2];
long long m25_sp1[M25_N], m25_sp2[M25_N];
int m25_sq, m25_pc, m25_pr[M25_N], m25_id1[M25_N], m25_id2[M25_N], m25_m;
bool m25_np[M25_N];
int m25_id(long long x) {
    return x <= m25_sq ? m25_id1[x] : m25_id2[m25_n / x];
}
long long m25_S(long long x, int j) {
    if (m25_pr[j] >= x) return 0;
    int k = m25_id(x);
    long long ans = ((m25_g2[k] - m25_g1[k]) - (m25_sp2[j] - m25_sp1[j])) % M25_MOD;
    if (ans < 0) ans += M25_MOD;
    for (int i = j + 1; i <= m25_pc && 1LL * m25_pr[i] * m25_pr[i] <= x; ++i) {
        long long pe = m25_pr[i];
        for (int e = 1; pe <= x; ++e, pe *= m25_pr[i]) {
            long long c = pe % M25_MOD;
            long long fv = c * ((c - 1 + M25_MOD) % M25_MOD) % M25_MOD;
            ans = (ans + fv * (m25_S(x / pe, i) + (e > 1))) % M25_MOD;
        }
    }
    return ans;
}
long long min25_solve(long long n) {
    m25_n = n, m25_sq = (int)sqrt((long double)n), m25_pc = m25_m = 0;
    fill_n(m25_np, m25_sq + 1, false);
    for (int i = 2; i <= m25_sq; ++i) {
        if (!m25_np[i]) {
            m25_pr[++m25_pc] = i;
            m25_sp1[m25_pc] = (m25_sp1[m25_pc - 1] + i) % M25_MOD;
            m25_sp2[m25_pc] = (m25_sp2[m25_pc - 1] + 1LL * i * i) % M25_MOD;
        }
        for (int j = 1; j <= m25_pc && i * m25_pr[j] <= m25_sq; ++j) {
            m25_np[i * m25_pr[j]] = true;
            if (i % m25_pr[j] == 0) break;
        }
    }
    for (long long l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        long long v = n / l, vm = v % M25_MOD;
        m25_w[++m25_m] = v;
        if (v <= m25_sq)
            m25_id1[v] = m25_m;
        else
            m25_id2[n / v] = m25_m;
        m25_g1[m25_m] =
            (vm * (vm + 1) % M25_MOD * M25_INV2 % M25_MOD - 1 + M25_MOD) % M25_MOD;
        m25_g2[m25_m] =
            (vm * (vm + 1) % M25_MOD * (2 * vm + 1) % M25_MOD * M25_INV6 % M25_MOD - 1 +
             M25_MOD) %
            M25_MOD;
    }
    for (int i = 1; i <= m25_pc; ++i) {
        long long p = m25_pr[i], p2 = p * p;
        for (int j = 1; j <= m25_m && m25_w[j] >= p2; ++j) {
            int k = m25_id(m25_w[j] / p);
            m25_g1[j] =
                (m25_g1[j] - p * (m25_g1[k] - m25_sp1[i - 1] + M25_MOD) % M25_MOD +
                 M25_MOD) %
                M25_MOD;
            m25_g2[j] =
                (m25_g2[j] -
                 p2 % M25_MOD * (m25_g2[k] - m25_sp2[i - 1] + M25_MOD) % M25_MOD +
                 M25_MOD) %
                M25_MOD;
        }
    }
    return (m25_S(n, 0) + 1) % M25_MOD;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
