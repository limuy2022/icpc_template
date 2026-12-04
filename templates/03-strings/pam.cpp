#include <bits/stdc++.h>
using namespace std;
// 回文自动机 PAM：0 为偶根(len=0)，1 为奇根(len=-1)；节点数-2 为本质不同回文串数
constexpr int PAM_N = 200005;
int pam_ch[PAM_N][26], pam_fail[PAM_N], pam_len[PAM_N], pam_cnt[PAM_N];
int pam_sz, pam_last, pam_n;
char pam_s[PAM_N];
void pam_init() {
    memset(pam_ch[0], 0, sizeof(pam_ch[0]));
    memset(pam_ch[1], 0, sizeof(pam_ch[1]));
    pam_len[0] = 0, pam_fail[0] = 1, pam_cnt[0] = 0;
    pam_len[1] = -1, pam_fail[1] = 1, pam_cnt[1] = 0;
    pam_sz = 2, pam_last = 0, pam_n = 0;
    pam_s[0] = '#'; // 哨兵
}
int pam_getfail(int u) {
    while (pam_s[pam_n - pam_len[u] - 1] != pam_s[pam_n]) u = pam_fail[u];
    return u;
}
void pam_extend(char ch) {
    pam_s[++pam_n] = ch;
    int c = ch - 'a', p = pam_getfail(pam_last);
    if (!pam_ch[p][c]) {
        int u = pam_sz++;
        memset(pam_ch[u], 0, sizeof(pam_ch[u]));
        pam_len[u] = pam_len[p] + 2;
        pam_fail[u] = pam_ch[pam_getfail(pam_fail[p])][c];
        pam_cnt[u] = 0;
        pam_ch[p][c] = u;
    }
    pam_last = pam_ch[p][c];
    ++pam_cnt[pam_last];
}
void pam_propagate() { // 构造完调用一次，汇总每个回文串总出现次数
    for (int i = pam_sz - 1; i >= 2; --i) pam_cnt[pam_fail[i]] += pam_cnt[i];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
