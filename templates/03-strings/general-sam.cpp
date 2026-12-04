#include <bits/stdc++.h>
using namespace std;
// 广义后缀自动机（多串插入 Trie 后 BFS 构建，O(sum |S|)，节点 1-based）
constexpr int GSAM_N = 400005;
int gsam_ch[GSAM_N][26], gsam_fa[GSAM_N], gsam_len[GSAM_N], gsam_tot;
void gsam_init() {
    gsam_tot = 1, fill_n(gsam_ch[1], 26, 0), gsam_fa[1] = gsam_len[1] = 0;
}
void gsam_insert_trie(const string& s) {
    int u = 1;
    for (char ch : s) {
        int c = ch - 'a';
        if (!gsam_ch[u][c]) {
            int v = ++gsam_tot;
            fill_n(gsam_ch[v], 26, 0), gsam_fa[v] = gsam_len[v] = 0;
            gsam_ch[u][c] = v;
        }
        u = gsam_ch[u][c];
    }
}
int gsam_extend(int last, int c) {
    int p = last, np = gsam_ch[p][c];
    gsam_len[np] = gsam_len[p] + 1;
    for (p = gsam_fa[p]; p && !gsam_ch[p][c]; p = gsam_fa[p]) gsam_ch[p][c] = np;
    if (!p) return gsam_fa[np] = 1, np;
    int q = gsam_ch[p][c];
    if (gsam_len[p] + 1 == gsam_len[q]) return gsam_fa[np] = q, np;
    int cl = ++gsam_tot;
    gsam_len[cl] = gsam_len[p] + 1, gsam_fa[cl] = gsam_fa[q];
    for (int i = 0; i < 26; ++i)
        gsam_ch[cl][i] = gsam_len[gsam_ch[q][i]] ? gsam_ch[q][i] : 0;
    gsam_fa[q] = gsam_fa[np] = cl;
    for (; p && gsam_ch[p][c] == q; p = gsam_fa[p]) gsam_ch[p][c] = cl;
    return np;
}
void gsam_build() {
    queue<pair<int, int>> q;
    for (int c = 0; c < 26; ++c)
        if (gsam_ch[1][c]) q.push({1, c});
    while (!q.empty()) {
        auto [p, c] = q.front();
        q.pop();
        int u = gsam_extend(p, c);
        for (int nc = 0; nc < 26; ++nc)
            if (gsam_ch[u][nc]) q.push({u, nc});
    }
}
long long gsam_distinct_substrings() {
    long long ans = 0;
    for (int i = 2; i <= gsam_tot; ++i) ans += gsam_len[i] - gsam_len[gsam_fa[i]];
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
