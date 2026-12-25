#include <bits/stdc++.h>
using namespace std;
// 1) 单调队列优化多重背包：物品 (重量 w, 价值 v, 数量 c)，容量 V，O(nV)
long long bounded_knapsack(int V, const vector<array<int, 3>>& items) {
    constexpr int KNAP_N = 200005;
    static long long buf[2][KNAP_N];
    auto dp = buf[0], ndp = buf[1];
    fill_n(dp, V + 1, 0);
    for (auto [w, v, c] : items) {
        if (c <= 0 || w > V) continue;
        if (w == 0) {
            if (v > 0)
                for (int j = 0; j <= V; ++j) dp[j] += 1LL * c * v;
            continue;
        }
        // 按容量对重量的余数分组，扣掉 k*v 后转化为滑动窗口最大值。
        for (int r = 0; r < w; ++r) {
            deque<int> dq; // 存 k = (j - r) / w
            for (int k = 0; r + k * w <= V; ++k) {
                long long val = dp[r + k * w] - 1LL * k * v;
                while (!dq.empty() &&
                       dp[r + dq.back() * w] - 1LL * dq.back() * v <= val)
                    dq.pop_back();
                dq.push_back(k);
                if (dq.front() < k - c) dq.pop_front();
                ndp[r + k * w] = dp[r + dq.front() * w] + 1LL * (k - dq.front()) * v;
            }
        }
        swap(dp, ndp);
    }
    return dp[V];
}
// 2) 数位 DP 记忆化框架：统计 [0, N] 中不含数字 4 且不含连续 "62" 的整数个数
long long digit_dp_count(long long N) {
    if (N < 0) return 0;
    string s = to_string(N);
    int len = (int)s.size();
    long long memo[20][2];
    for (int i = 0; i < len; i++) memo[i][0] = memo[i][1] = -1;
    function<long long(int, bool, bool)> dfs = [&](int pos, bool is6,
                                                   bool tight) -> long long {
        if (pos == len) return 1;
        // 只有前缀已经小于上界时，剩余数位的方案数才能跨前缀复用。
        if (!tight && memo[pos][is6] != -1) return memo[pos][is6];
        int up = tight ? (s[pos] - '0') : 9;
        long long res = 0;
        for (int d = 0; d <= up; ++d) {
            if (d == 4 || (is6 && d == 2)) continue;
            res += dfs(pos + 1, d == 6, tight && d == up);
        }
        if (!tight) memo[pos][is6] = res;
        return res;
    };
    return dfs(0, false, true);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
