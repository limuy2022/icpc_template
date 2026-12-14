#include <bits/stdc++.h>
using namespace std;
namespace PTR {
// 可持久化 01-Trie（区间最大异或值，最高 30 位）
constexpr int PTR_M = 3200005, PTR_B = 29;
int ch[PTR_M][2], cnt[PTR_M], tot;
void init() {
    tot = 0;
}
int insert(int pre, int x) {
    int rt = ++tot, u = rt;
    ch[u][0] = ch[pre][0], ch[u][1] = ch[pre][1];
    cnt[u] = cnt[pre] + 1;
    for (int b = PTR_B; b >= 0; --b) {
        int bit = (x >> b) & 1, nxt = ++tot, p = ch[pre][bit];
        ch[nxt][0] = ch[p][0], ch[nxt][1] = ch[p][1];
        cnt[nxt] = cnt[p] + 1;
        ch[u][bit] = nxt, u = nxt, pre = p;
    }
    return rt;
}
int max_xor(int u, int v, int x) { // 版本区间 (u, v] 最大异或
    int ans = 0;
    for (int b = PTR_B; b >= 0; --b) {
        int bit = (x >> b) & 1;
        // 两版本计数差为正才表示该分支在询问区间中出现过。
        if (cnt[ch[v][bit ^ 1]] - cnt[ch[u][bit ^ 1]] > 0)
            ans |= 1 << b, u = ch[u][bit ^ 1], v = ch[v][bit ^ 1];
        else
            u = ch[u][bit], v = ch[v][bit];
    }
    return ans;
}
} // namespace PTR
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
