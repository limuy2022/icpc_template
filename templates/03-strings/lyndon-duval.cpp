#include <bits/stdc++.h>
using namespace std;
// Lyndon 分解（Duval 算法，O(n) 时间 O(1) 额外空间，0-based）
// 返回所有 Lyndon 因子区间 [l, r]（闭区间）
vector<pair<int, int>> lyndon_duval(const string& s) {
    int n = (int)s.size(), i = 0;
    vector<pair<int, int>> res;
    while (i < n) {
        int j = i + 1, k = i;
        // 按无符号字节比较，保证 >= 0x80 字节与字典序一致。
        while (j < n && (unsigned char)s[k] <= (unsigned char)s[j]) {
            if ((unsigned char)s[k] < (unsigned char)s[j])
                k = i;
            else
                ++k;
            ++j;
        }
        // j-k 是当前因子的长度，一次输出连续重复的各段。
        while (i <= k) res.push_back({i, i + j - k - 1}), i += j - k;
    }
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
