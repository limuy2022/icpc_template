#include <bits/stdc++.h>
using namespace std;
namespace STree {
// 后缀树（Ukkonen 算法 O(n) 在线构建，字符集含结尾哨兵，1-based）
constexpr int STREE_N = 400005, STREE_INF = 1e9;
int l[STREE_N], len[STREE_N] = {STREE_INF, STREE_INF}, link[STREE_N] = {0, 1};
int tot = 1, rem, cur = 1;
map<int, int> ch[STREE_N];
int s[STREE_N], n;
int node(int start, int size0) {
    int u = ++tot;
    l[u] = start, len[u] = size0, link[u] = 1, ch[u].clear();
    return u;
}
void init() {
    tot = n = rem = 0, cur = 1;
    len[0] = STREE_INF, node(0, STREE_INF);
}
void extend(int c) {
    s[++n] = c, ++rem;
    for (int last = 1; rem;) {
        // 跨过整条压缩边，把待匹配位置移到下一条边内。
        while (rem > len[ch[cur][s[n - rem + 1]]]) {
            cur = ch[cur][s[n - rem + 1]];
            rem -= len[cur];
        }
        int& v = ch[cur][s[n - rem + 1]];
        int t = s[l[v] + rem - 1];
        if (!v || c == t) {
            if (last != 1) link[last] = cur;
            last = cur;
            if (!v)
                v = node(n, STREE_INF);
            else
                break;
        } else {
            // 边内失配：公共段长 rem-1，旧边截去前缀，新叶从 n 开始。
            int u = node(l[v], rem - 1);
            ch[u][c] = node(n, STREE_INF), ch[u][t] = v;
            l[v] += rem - 1, len[v] -= rem - 1;
            if (last != 1) link[last] = u;
            v = last = u;
        }
        if (cur == 1)
            --rem;
        else
            cur = link[cur];
    }
}
// 统计所有本质不同非空子串数（需在末尾未加哨兵时调用）
long long distinct_substrings() {
    long long ans = 0;
    // 叶边的右端随输入增长，统计时截到当前串尾。
    for (int u = 2; u <= tot; ++u) ans += min(len[u], n - l[u] + 1);
    return ans;
}
} // namespace STree
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
