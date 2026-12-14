#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 1) 折半搜索（Meet in the Middle）：从 n <= 40 个正数选子集，求 <= cap 的最大和
long long mitm_max_subset(const vector<long long>& a, long long cap) {
    int n = (int)a.size(), m = n / 2;
    auto gen = [&](int l, int r) {
        vector<long long> s = {0};
        for (int i = l; i < r; ++i) {
            int sz = (int)s.size();
            for (int j = 0; j < sz; ++j)
                if (s[j] + a[i] <= cap) s.push_back(s[j] + a[i]);
        }
        return s;
    };
    auto L = gen(0, m), R = gen(m, n);
    sort(R.begin(), R.end());
    long long ans = 0;
    for (long long x : L) {
        auto it = upper_bound(R.begin(), R.end(), cap - x);
        if (it != R.begin()) ans = max(ans, x + *prev(it));
    }
    return ans;
}
// 2) Alpha-Beta 剪枝博弈搜索通用框架（以固定博弈树为例）
// 叶子无出边，val[u] 为先手估值；maximizing = true 表示先手轮
int alpha_beta(int u, int alpha, int beta, bool maximizing, const Graph& ch,
               const int val[]) {
    if (!ch.head[u]) return val[u];
    if (maximizing) {
        int best = INT_MIN;
        for (int i = ch.head[u]; i; i = ch.line[i].next) {
            int v = ch.line[i].v;
            best = max(best, alpha_beta(v, alpha, beta, false, ch, val));
            alpha = max(alpha, best);
            // 当前下界已达到对手能接受的上界，剩余孩子不会改变祖先决策。
            if (alpha >= beta) break; // Beta 剪枝
        }
        return best;
    }
    int best = INT_MAX;
    for (int i = ch.head[u]; i; i = ch.line[i].next) {
        int v = ch.line[i].v;
        best = min(best, alpha_beta(v, alpha, beta, true, ch, val));
        beta = min(beta, best);
        if (alpha >= beta) break; // Alpha 剪枝
    }
    return best;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
