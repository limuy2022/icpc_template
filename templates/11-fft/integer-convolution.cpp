#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "fft.cpp"
#endif // PDF: endhide
vector<long long> convolution_fft(const vector<long long>& a,
                                  const vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1, n = 1;
    // 补到不小于结果长度的二次幂，避免循环卷积首尾相加。
    while (n < need) n <<= 1;
    static C fa[FFT_N], fb[FFT_N];
    fill_n(fa, n, C{}), fill_n(fb, n, C{});
    for (int i = 0; i < (int)a.size(); ++i) fa[i] = {(double)a[i], 0};
    for (int i = 0; i < (int)b.size(); ++i) fb[i] = {(double)b[i], 0};
    fft(fa, n, 1), fft(fb, n, 1);
    for (int i = 0; i < n; ++i) fa[i] = fa[i] * fb[i];
    fft(fa, n, -1);
    vector<long long> res(need);
    for (int i = 0; i < need; ++i) res[i] = llround(fa[i].x);
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
