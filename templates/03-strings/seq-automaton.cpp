#include <bits/stdc++.h>
using namespace std;
namespace SEQA {
// 序列自动机（子序列匹配 O(|t|) 与本质不同非空子序列计数，0-based）
constexpr int SEQA_N = 200005;
int nx[SEQA_N][26], n;
void build(const string& s) {
    n = (int)s.size();
    fill_n(nx[n], 26, -1);
    // nx[i][c] 是从 i 开始首次匹配 c 后的下一位置，-1 表示不存在。
    for (int i = n - 1; i >= 0; --i) {
        copy(nx[i + 1], nx[i + 1] + 26, nx[i]);
        nx[i][s[i] - 'a'] = i + 1;
    }
}
bool is_subseq(const string& t) {
    int p = 0;
    for (char ch : t) {
        p = nx[p][ch - 'a'];
        if (p == -1) return false;
    }
    return true;
}
long long count_distinct(long long mod) {
    // 按首字符分类且只取最早匹配，初值 1 代表空串，最后扣除。
    static long long dp[SEQA_N];
    fill_n(dp, n + 1, 1);
    for (int i = n - 1; i >= 0; --i)
        for (int c = 0; c < 26; ++c)
            if (nx[i][c] != -1) dp[i] = (dp[i] + dp[nx[i][c]]) % mod;
    return (dp[0] - 1 + mod) % mod;
}
} // namespace SEQA
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
