#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "ntt.cpp"
#endif // PDF: endhide
// Bostan-Mori：O(d log d log n) 求 [x^n] P(x) / Q(x)
int bostan_mori(vector<int> p, vector<int> q, long long n) {
    // 同乘 Q(-x) 后分母只剩偶次项，分子按 n 的奇偶取一半。
    for (; n > 0; n >>= 1) {
        vector<int> qn = q;
        for (int i = 1; i < (int)qn.size(); i += 2)
            if (qn[i]) qn[i] = NTT_MOD - qn[i];
        auto pq = convolution_ntt(p, qn), qq = convolution_ntt(q, qn);
        p.clear();
        for (int i = (int)(n & 1); i < (int)pq.size(); i += 2) p.push_back(pq[i]);
        q.clear();
        for (int i = 0; i < (int)qq.size(); i += 2) q.push_back(qq[i]);
    }
    if (p.empty()) return 0;
    return (int)(1LL * p[0] * ntt_pow(q[0], NTT_MOD - 2) % NTT_MOD);
}
// 常系数齐次线性递推：a[i] = sum c[j] * a[i-1-j]，求 a[n]
int linear_recurrence(const vector<int>& a, const vector<int>& c, long long n) {
    int k = (int)c.size();
    if (n < (long long)a.size()) return a[(int)n];
    vector<int> q(k + 1);
    q[0] = 1;
    for (int i = 0; i < k; ++i) q[i + 1] = c[i] ? NTT_MOD - c[i] : 0;
    auto p = convolution_ntt({a.begin(), a.begin() + k}, q);
    p.resize(k);
    return bostan_mori(p, q, n);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
