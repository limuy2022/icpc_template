#include <bits/stdc++.h>
using namespace std;
// 点分治：统计无根带权树上距离 <= K 的无序点对个数，O(n log^2 n)，1-based
constexpr int CD_N = 100005;
vector<pair<int, int>> cd_g[CD_N];
int cd_sz[CD_N], cd_mx[CD_N], cd_rt, cd_all, cd_K;
bool cd_vis[CD_N];
long long cd_ans;
void cd_init(int n) {
    for (int i = 1; i <= n; ++i) cd_g[i].clear(), cd_vis[i] = false;
    cd_ans = 0;
}
void cd_find_rt(int u, int p) {
    cd_sz[u] = 1, cd_mx[u] = 0;
    for (auto [v, w] : cd_g[u])
        if (v != p && !cd_vis[v]) {
            cd_find_rt(v, u), cd_sz[u] += cd_sz[v];
            cd_mx[u] = max(cd_mx[u], cd_sz[v]);
        }
    cd_mx[u] = max(cd_mx[u], cd_all - cd_sz[u]);
    if (!cd_rt || cd_mx[u] < cd_mx[cd_rt]) cd_rt = u;
}
void cd_collect(int u, int p, int d, vector<int>& ds) {
    if (d > cd_K) return;
    ds.push_back(d);
    for (auto [v, w] : cd_g[u])
        if (v != p && !cd_vis[v]) cd_collect(v, u, d + w, ds);
}
long long cd_calc(int u, int d0) {
    static vector<int> ds;
    ds.clear(), cd_collect(u, 0, d0, ds);
    sort(ds.begin(), ds.end());
    long long res = 0;
    for (int l = 0, r = (int)ds.size() - 1; l < r; ++l) {
        while (l < r && ds[l] + ds[r] > cd_K) --r;
        res += r - l;
    }
    return res;
}
void cd_solve(int u) {
    cd_vis[u] = true, cd_ans += cd_calc(u, 0);
    for (auto [v, w] : cd_g[u])
        if (!cd_vis[v]) {
            cd_ans -= cd_calc(v, w);
            cd_all = cd_sz[v], cd_rt = 0, cd_find_rt(v, u);
            cd_solve(cd_rt);
        }
}
long long centroid_decomp_pairs(int n, int K) {
    cd_K = K, cd_all = n, cd_rt = 0, cd_find_rt(1, 0), cd_solve(cd_rt);
    return cd_ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
