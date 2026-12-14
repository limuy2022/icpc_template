#include <bits/stdc++.h>
using namespace std;
constexpr int NTT_MOD = 998244353, NTT_G = 3;
int ntt_pow(long long a, long long e) {
    long long r = 1;
    for (; e; e >>= 1, a = a * a % NTT_MOD)
        if (e & 1) r = r * a % NTT_MOD;
    return (int)r;
}
void ntt(vector<int>& a, int inv) { // inv = 1 正变换，-1 逆变换
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        if (i < (j ^= bit)) swap(a[i], a[j]);
    }
    // 每层需要 len 次单位根，变换长度必须整除 NTT_MOD-1。
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        long long wn = ntt_pow(NTT_G, (NTT_MOD - 1) / len);
        if (inv == -1) wn = ntt_pow(wn, NTT_MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j, w = w * wn % NTT_MOD) {
                int u = a[i + j], v = (int)(a[i + j + half] * w % NTT_MOD);
                a[i + j] = u + v >= NTT_MOD ? u + v - NTT_MOD : u + v;
                a[i + j + half] = u - v < 0 ? u - v + NTT_MOD : u - v;
            }
        }
    }
    // 逆变换换用逆根后还要除以 n，才能还原系数。
    if (inv == -1) {
        long long in = ntt_pow(n, NTT_MOD - 2);
        for (int& x : a) x = (int)(x * in % NTT_MOD);
    }
}
vector<int> convolution_ntt(vector<int> a, vector<int> b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    a.resize(n), b.resize(n);
    ntt(a, 1), ntt(b, 1);
    for (int i = 0; i < n; ++i) a[i] = (int)(1LL * a[i] * b[i] % NTT_MOD);
    ntt(a, -1);
    a.resize(need);
    return a;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
