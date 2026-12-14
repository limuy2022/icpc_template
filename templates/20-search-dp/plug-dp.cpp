#include <bits/stdc++.h>
using namespace std;
// 轮廓线 / 插头 DP：n x m 网格用 1x2 骨牌完全覆盖的方案数，O(n * m * 2^m)（m <= 16）
long long plug_dp_domino(int n, int m) {
    if (n < m) swap(n, m);
    int S = 1 << m;
    constexpr int PLUG_M = 16;
    static long long buf[2][1 << PLUG_M];
    auto dp = buf[0], ndp = buf[1];
    fill_n(dp, S, 0);
    dp[0] = 1;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            fill_n(ndp, S, 0);
            for (int mask = 0; mask < S; ++mask) {
                long long v = dp[mask];
                if (!v) continue;
                if (mask >> j & 1) {
                    ndp[mask ^ (1 << j)] += v; // 当前格已被上方或左侧的骨牌覆盖
                } else {
                    ndp[mask | (1 << j)] += v; // 竖放骨牌向下伸出
                    if (j + 1 < m && !(mask >> (j + 1) & 1))
                        ndp[mask | (1 << (j + 1))] += v; // 横放骨牌占 (i,j) 与 (i,j+1)
                }
            }
            swap(dp, ndp);
        }
    // 最后一行下方不能再伸出骨牌，因此只取轮廓为空的状态。
    return dp[0];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
