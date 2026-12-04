#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../15-data-structures/dsu-advanced.cpp"
#endif // PDF: endhide
// 线段树分治（时间轴 [1..T] 动态加删边维护连通块数，依赖 rdsu_*）
constexpr int SD_T = 100005;
int sd_n, sd_T, sd_ans[SD_T];
vector<pair<int, int>> sd_e[SD_T << 2];
void sd_init(int n, int T) {
    sd_n = n, sd_T = T;
    for (int i = 1; i <= 4 * T; ++i) sd_e[i].clear();
}
void sd_add(int u, int l, int r, int ql, int qr, pair<int, int> e) {
    if (ql > qr) return;
    if (ql <= l && r <= qr) return sd_e[u].push_back(e);
    int mid = (l + r) >> 1;
    if (ql <= mid) sd_add(u << 1, l, mid, ql, qr, e);
    if (qr > mid) sd_add(u << 1 | 1, mid + 1, r, ql, qr, e);
}
void sd_dfs(int u, int l, int r) {
    int snap = rdsu_top;
    for (auto [x, y] : sd_e[u]) rdsu_unite(x, y);
    if (l == r) {
        sd_ans[l] = rdsu_comps;
    } else {
        int mid = (l + r) >> 1;
        sd_dfs(u << 1, l, mid), sd_dfs(u << 1 | 1, mid + 1, r);
    }
    rdsu_rollback(snap);
}
void sd_solve() {
    rdsu_init(sd_n);
    sd_dfs(1, 1, sd_T);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
