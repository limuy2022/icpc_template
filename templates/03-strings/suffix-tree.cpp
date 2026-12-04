#include <bits/stdc++.h>
using namespace std;
// 后缀树（Ukkonen 算法 O(n) 在线构建，字符集含结尾哨兵，0-based）
constexpr int STREE_N = 400005, STREE_INF = 1e9;
int st_l[STREE_N], st_len[STREE_N], st_link[STREE_N], st_tot, st_rem, st_pos, st_cur;
map<int, int> st_ch[STREE_N];
int st_s[STREE_N], st_n;
int st_new(int l, int len) {
    int u = ++st_tot;
    st_l[u] = l, st_len[u] = len, st_link[u] = 1, st_ch[u].clear();
    return u;
}
void st_init() {
    st_tot = st_n = st_rem = st_pos = 0, st_cur = 1;
    st_len[0] = STREE_INF, st_new(0, STREE_INF);
}
void st_extend(int c) {
    st_s[++st_n] = c, ++st_rem;
    for (int last = 1; st_rem;) {
        while (st_rem > st_len[st_ch[st_cur][st_s[st_n - st_rem + 1]]]) {
            st_cur = st_ch[st_cur][st_s[st_n - st_rem + 1]];
            st_rem -= st_len[st_cur];
        }
        int& v = st_ch[st_cur][st_s[st_n - st_rem + 1]];
        int t = st_s[st_l[v] + st_rem - 1];
        if (!v || c == t) {
            st_link[last] = st_cur, last = st_cur;
            if (!v)
                v = st_new(st_n, STREE_INF);
            else
                break;
        } else {
            int u = st_new(st_l[v], st_rem - 1);
            st_ch[u][c] = st_new(st_n, STREE_INF), st_ch[u][t] = v;
            st_l[v] += st_rem - 1, st_len[v] -= st_rem - 1;
            v = st_link[last] = u, last = u;
        }
        if (st_cur == 1)
            --st_rem;
        else
            st_cur = st_link[st_cur];
    }
}
// 统计所有本质不同非空子串数（需在末尾未加哨兵时调用）
long long st_distinct_substrings() {
    long long ans = 0;
    for (int u = 2; u <= st_tot; ++u) ans += min(st_len[u], st_n - st_l[u] + 1);
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
