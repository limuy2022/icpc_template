#include <bits/stdc++.h>
using namespace std;
// 1) 决策单调性分治：dp[k][i] = min_{j < i} (dp[k-1][j] + cost(j+1, i))，O(K n log n)
template <class Cost> const long long* dnc_dp(int n, int K, Cost cost) {
    constexpr long long INF = 1LL << 60;
    constexpr int DNC_N = 200005;
    static long long buf[2][DNC_N];
    auto prev_dp = buf[0], cur_dp = buf[1];
    fill_n(prev_dp, n + 1, INF);
    prev_dp[0] = 0;
    function<void(int, int, int, int)> solve = [&](int l, int r, int optl, int optr) {
        if (l > r) return;
        int mid = (l + r) >> 1, best_j = optl;
        long long best_v = INF;
        // 中点最优决策把候选范围分给左右两半，前提是最优下标单调。
        for (int j = optl; j <= min(mid - 1, optr); ++j) {
            if (prev_dp[j] >= INF) continue;
            long long v = prev_dp[j] + cost(j + 1, mid);
            if (v < best_v) best_v = v, best_j = j;
        }
        cur_dp[mid] = best_v;
        solve(l, mid - 1, optl, best_j), solve(mid + 1, r, best_j, optr);
    };
    for (int k = 1; k <= K; ++k) {
        fill_n(cur_dp, n + 1, INF);
        solve(1, n, 0, n - 1);
        swap(prev_dp, cur_dp);
    }
    return prev_dp;
}
// 2) Slope Trick：每次操作将序列元素 +-1，求使数组非降的最小代价，O(n log n)
long long slope_trick_nondec(const vector<long long>& a) {
    priority_queue<long long> pq;
    long long cost = 0;
    for (long long x : a) {
        pq.push(x);
        if (pq.top() > x) {
            cost += pq.top() - x;
            pq.pop(), pq.push(x);
        }
    }
    return cost;
}
// 3) WQS 二分（带权二分）示例：选恰好 K 段互不相交子段的最大和（凸函数降维）
// check(pen) 返回 {每选一段扣 pen 时的最大收益, 最优段数（尽量少）}
long long wqs_max_k_subarrays(const vector<long long>& a, int K) {
    int n = (int)a.size();
    if (K <= 0) return 0;
    auto check = [&](long long pen) -> pair<__int128_t, int> {
        pair<__int128_t, int> dp0 = {0, 0}, dp1 = {0, 0};
        for (int i = 0; i < n; ++i) {
            pair<__int128_t, int> st = {dp0.first + a[i] - pen, dp0.second - 1};
            pair<__int128_t, int> ndp1 =
                i ? max(make_pair(dp1.first + a[i], dp1.second), st) : st;
            dp0 = max(dp0, ndp1), dp1 = ndp1;
        }
        return {dp0.first, -dp0.second};
    };
    long long mn = 0, pos = 0;
    for (long long x : a) mn = min(mn, x), pos += max(0LL, x);
    long long l = mn - 1, r = pos + 1;
    // 惩罚越大选择数越少，二分首次不超过 K 的惩罚值（允许负惩罚达恰好 K 段）。
    while (l < r) {
        long long mid = l + ((r - l) >> 1);
        if (check(mid).second <= K)
            r = mid;
        else
            l = mid + 1;
    }
    return (long long)(check(l).first + (__int128_t)l * K);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
