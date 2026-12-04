#include <bits/stdc++.h>
using namespace std;
// 可持久化 01-Trie（区间最大异或值，最高 30 位）
constexpr int PTR_M = 3200005, PTR_B = 29;
int ptr_ch[PTR_M][2], ptr_cnt[PTR_M], ptr_tot;
void ptr_init() {
    ptr_tot = 0;
}
int ptr_insert(int pre, int x) {
    int rt = ++ptr_tot, u = rt;
    ptr_ch[u][0] = ptr_ch[pre][0], ptr_ch[u][1] = ptr_ch[pre][1];
    ptr_cnt[u] = ptr_cnt[pre] + 1;
    for (int b = PTR_B; b >= 0; --b) {
        int bit = (x >> b) & 1, nxt = ++ptr_tot, p = ptr_ch[pre][bit];
        ptr_ch[nxt][0] = ptr_ch[p][0], ptr_ch[nxt][1] = ptr_ch[p][1];
        ptr_cnt[nxt] = ptr_cnt[p] + 1;
        ptr_ch[u][bit] = nxt, u = nxt, pre = p;
    }
    return rt;
}
int ptr_max_xor(int u, int v, int x) { // 版本区间 (u, v] 最大异或
    int ans = 0;
    for (int b = PTR_B; b >= 0; --b) {
        int bit = (x >> b) & 1;
        if (ptr_cnt[ptr_ch[v][bit ^ 1]] - ptr_cnt[ptr_ch[u][bit ^ 1]] > 0)
            ans |= 1 << b, u = ptr_ch[u][bit ^ 1], v = ptr_ch[v][bit ^ 1];
        else
            u = ptr_ch[u][bit], v = ptr_ch[v][bit];
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
