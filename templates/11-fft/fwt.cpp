#include <bits/stdc++.h>
using namespace std;
// 快速沃尔什变换 FWT：支持 OR / AND / XOR 位运算卷积（长度须为 2 的幂），O(n log n)
constexpr int FWT_MOD = 998244353;
void fwt_or(vector<int>& a, int inv) { // inv = 1 正变换，-1 逆变换
    int n = (int)a.size();
    // OR 向含该位的集合累加，AND 方向相反；逆变换改加为减。
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += len << 1)
            for (int j = 0; j < len; ++j)
                a[i + j + len] =
                    (a[i + j + len] + 1LL * inv * a[i + j] + FWT_MOD) % FWT_MOD;
}
void fwt_and(vector<int>& a, int inv) {
    int n = (int)a.size();
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += len << 1)
            for (int j = 0; j < len; ++j)
                a[i + j] = (a[i + j] + 1LL * inv * a[i + j + len] + FWT_MOD) % FWT_MOD;
}
void fwt_xor(vector<int>& a, int inv) {
    int n = (int)a.size();
    const long long inv2 = (FWT_MOD + 1) / 2;
    // XOR 蝶形做两次得到原值的两倍，逆变换每层都要除以 2。
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += len << 1)
            for (int j = 0; j < len; ++j) {
                int u = a[i + j], v = a[i + j + len];
                a[i + j] = (u + v) % FWT_MOD;
                a[i + j + len] = (u - v + FWT_MOD) % FWT_MOD;
                if (inv == -1) {
                    a[i + j] = (int)(a[i + j] * inv2 % FWT_MOD);
                    a[i + j + len] = (int)(a[i + j + len] * inv2 % FWT_MOD);
                }
            }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
