#include <bits/stdc++.h>
using namespace std;
// 序列自动机（子序列匹配 O(|t|) 与本质不同非空子序列计数，0-based）
constexpr int SEQA_N = 200005;
int seqa_nx[SEQA_N][26], seqa_n;
void seqa_build(const string& s) {
    seqa_n = (int)s.size();
    fill_n(seqa_nx[seqa_n], 26, -1);
    for (int i = seqa_n - 1; i >= 0; --i) {
        copy(seqa_nx[i + 1], seqa_nx[i + 1] + 26, seqa_nx[i]);
        seqa_nx[i][s[i] - 'a'] = i + 1;
    }
}
bool seqa_is_subseq(const string& t) {
    int p = 0;
    for (char ch : t) {
        p = seqa_nx[p][ch - 'a'];
        if (p == -1) return false;
    }
    return true;
}
long long seqa_count_distinct(long long mod) {
    vector<long long> dp(seqa_n + 1, 1);
    for (int i = seqa_n - 1; i >= 0; --i)
        for (int c = 0; c < 26; ++c)
            if (seqa_nx[i][c] != -1) dp[i] = (dp[i] + dp[seqa_nx[i][c]]) % mod;
    return (dp[0] - 1 + mod) % mod;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
