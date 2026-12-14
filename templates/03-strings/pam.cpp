#include <bits/stdc++.h>
using namespace std;
namespace PAM {
// 回文自动机 PAM：0 为偶根(len=0)，1 为奇根(len=-1)；节点数-2 为本质不同回文串数
constexpr int PAM_N = 200005;
int ch[PAM_N][26], fail[PAM_N], len[PAM_N], cnt[PAM_N];
int sz, last, n;
char s[PAM_N];
void init() {
    memset(ch[0], 0, sizeof(ch[0]));
    memset(ch[1], 0, sizeof(ch[1]));
    len[0] = 0, fail[0] = 1, cnt[0] = 0;
    len[1] = -1, fail[1] = 1, cnt[1] = 0;
    sz = 2, last = 0, n = 0;
    s[0] = '#'; // 哨兵
}
int getfail(int u) {
    // 沿 fail 找能被新字符包住的最长后缀，奇根一定匹配。
    while (s[n - len[u] - 1] != s[n]) u = fail[u];
    return u;
}
void extend(char c0) {
    s[++n] = c0;
    int c = c0 - 'a', p = getfail(last);
    if (!ch[p][c]) {
        int u = sz++;
        memset(ch[u], 0, sizeof(ch[u]));
        len[u] = len[p] + 2;
        fail[u] = ch[getfail(fail[p])][c];
        cnt[u] = 0;
        ch[p][c] = u;
    }
    last = ch[p][c];
    ++cnt[last];
}
void propagate() { // 构造完调用一次，汇总每个回文串总出现次数
    // fail 指向更早建立的短回文，倒序累加不会漏掉间接贡献。
    for (int i = sz - 1; i >= 2; --i) cnt[fail[i]] += cnt[i];
}
} // namespace PAM
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
