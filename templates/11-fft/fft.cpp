#include <bits/stdc++.h>
using namespace std;
template <class F> struct Cpx {
    F x, y;
    Cpx operator+(Cpx o) const { return {x + o.x, y + o.y}; }
    Cpx operator-(Cpx o) const { return {x - o.x, y - o.y}; }
    Cpx operator*(Cpx o) const { return {x * o.x - y * o.y, x * o.y + y * o.x}; }
};
using C = Cpx<double>;
constexpr int FFT_N = 1 << 21;
template <class F> void fft(Cpx<F> a[], int n, int inv) { // inv = 1 正变换，-1 逆变换
    static Cpx<F> w[FFT_N / 2];
    // 蝶形运算前做位逆序置换，让最底层要合并的两项相邻。
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        if (i < (j ^= bit)) swap(a[i], a[j]);
    }
    static const F PI = acosl(-1.0L);
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        F ang = inv * (F)2 * PI / len;
        // 同一层共用旋转因子，按角度直接计算以免连乘积累误差。
        for (int j = 0; j < half; ++j) w[j] = {cos(ang * j), sin(ang * j)};
        for (int i = 0; i < n; i += len)
            for (int j = 0; j < half; ++j) {
                Cpx<F> u = a[i + j], v = a[i + j + half] * w[j];
                a[i + j] = u + v;
                a[i + j + half] = u - v;
            }
    }
    if (inv == -1)
        for (int i = 0; i < n; i++) a[i].x /= n, a[i].y /= n;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
