#include <bits/stdc++.h>
using namespace std;
// 高斯-勒让德求积：n 点对 2n-1 次多项式精确，光滑高精度与重积分首选
namespace GL {
constexpr int GL_N = 128;
using ld = long double;
ld x[GL_N], w[GL_N];
int m;
// 预处理 [-1, 1] 上 n 个节点与权重，对称性仅算前 ceil(n/2) 个零点。
void init(int n) {
    m = n;
    const ld pi = acosl(-1.0L);
    for (int i = 0; i < (n + 1) / 2; ++i) {
        ld z = cosl(pi * (i + 0.75L) / (n + 0.5L)), dz, dp;
        // 牛顿迭代求 P_n(z)=0，限 32 轮兜底避免舍入振荡死循环。
        for (int it = 0; it < 32; ++it) {
            ld p0 = 1.0L, p1 = z;
            // 勒让德递推：k P_k = (2k-1) z P_{k-1} - (k-1) P_{k-2}
            for (int k = 2; k <= n; ++k) {
                ld p2 = ((2 * k - 1) * z * p1 - (k - 1) * p0) / k;
                p0 = p1, p1 = p2;
            }
            dp = n * (z * p1 - p0) / (z * z - 1.0L);
            dz = p1 / dp, z -= dz;
            if (fabsl(dz) <= 1e-18L) break;
        }
        x[i] = -z, x[n - 1 - i] = z;
        w[i] = w[n - 1 - i] = 2.0L / ((1.0L - z * z) * dp * dp);
    }
}
// 单段求积：[-1, 1] 映射到 [l, r]，节点严格在开区间 (l, r) 内。
template <class F> ld query(const F& f, ld l, ld r) {
    ld mid = 0.5L * (l + r), half = 0.5L * (r - l), ans = 0;
    for (int i = 0; i < m; ++i) ans += w[i] * f(mid + half * x[i]);
    return ans * half;
}
// 复合求积：将 [l, r] 等分为 segs 段逐段做 m 点求积，适合宽区间或振荡。
template <class F> ld integrate(const F& f, ld l, ld r, int segs = 1) {
    ld step = (r - l) / segs, ans = 0;
    for (int i = 0; i < segs; ++i) ans += query(f, l + i * step, l + (i + 1) * step);
    return ans;
}
// 自适应求积：推荐先 init(8) 或 init(16)，兼顾尖点与高精度。
template <class F> ld adapt(const F& f, ld l, ld r, ld eps, ld whole, int depth) {
    ld mid = 0.5L * (l + r);
    ld left = query(f, l, mid), right = query(f, mid, r);
    // 至少细分 2 层防窄峰早停，判差 <= eps 避免尖点处外推过早收敛。
    if (depth <= 0 || (depth <= 18 && fabsl(left + right - whole) <= eps))
        return left + right;
    return adapt(f, l, mid, eps * 0.5L, left, depth - 1) +
           adapt(f, mid, r, eps * 0.5L, right, depth - 1);
}
template <class F> ld adaptive(const F& f, ld l, ld r, ld eps = 1e-12L) {
    return adapt(f, l, r, eps, query(f, l, r), 20);
}
} // namespace GL
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
