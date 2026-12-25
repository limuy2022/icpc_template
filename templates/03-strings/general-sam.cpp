#include <bits/stdc++.h>
using namespace std;
namespace GSAM {
// 广义后缀自动机（多串插入 Trie 后 BFS 构建，O(sum |S|)，节点 1-based）
constexpr int GSAM_N = 400005;
int ch[GSAM_N][26], fa[GSAM_N], len[GSAM_N], tot = 1;
void init() {
    tot = 1, fill_n(ch[1], 26, 0), fa[1] = len[1] = 0;
}
void insert_trie(const string& s) {
    int u = 1;
    for (char c0 : s) {
        int c = c0 - 'a';
        if (!ch[u][c]) {
            int v = ++tot;
            fill_n(ch[v], 26, 0), fa[v] = len[v] = 0;
            ch[u][c] = v;
        }
        u = ch[u][c];
    }
}
int extend(int last, int c) {
    int p = last, np = ch[p][c];
    len[np] = len[p] + 1;
    for (p = fa[p]; p && !ch[p][c]; p = fa[p]) ch[p][c] = np;
    if (!p) return fa[np] = 1, np;
    int q = ch[p][c];
    if (len[p] + 1 == len[q]) return fa[np] = q, np;
    int cl = ++tot;
    len[cl] = len[p] + 1, fa[cl] = fa[q];
    // len 为 0 的目标还只是 Trie 节点，克隆时不能复制这条边。
    for (int i = 0; i < 26; ++i) ch[cl][i] = len[ch[q][i]] ? ch[q][i] : 0;
    fa[q] = fa[np] = cl;
    for (; p && ch[p][c] == q; p = fa[p]) ch[p][c] = cl;
    return np;
}
void build() {
    // 按层扩展原 Trie 的边，共用前缀只处理一次。
    queue<pair<int, int>> q;
    for (int c = 0; c < 26; ++c)
        if (ch[1][c]) q.push({1, c});
    while (!q.empty()) {
        auto [p, c] = q.front();
        q.pop();
        int u = extend(p, c);
        for (int nc = 0; nc < 26; ++nc)
            if (ch[u][nc]) q.push({u, nc});
    }
}
long long distinct_substrings() {
    long long ans = 0;
    // 每个状态贡献的长度区间是 (len[fa[i]],len[i]]。
    for (int i = 2; i <= tot; ++i) ans += len[i] - len[fa[i]];
    return ans;
}
} // namespace GSAM
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
