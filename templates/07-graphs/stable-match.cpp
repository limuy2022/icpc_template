#include <bits/stdc++.h>
using namespace std;
// 稳定匹配（Gale-Shapley 延迟接受算法，O(n^2)，1-based）
// pref_m[u][0..n-1] 为男 u 的偏好序；pref_w[v][0..n-1] 为女 v 的偏好序
// 返回 match_m[1..n]（男 u 匹配的女生编号）
vector<int> stable_match(int n, const vector<vector<int>>& pref_m,
                         const vector<vector<int>>& pref_w) {
    vector<vector<int>> rk_w(n + 1, vector<int>(n + 1));
    for (int v = 1; v <= n; ++v)
        for (int i = 0; i < n; ++i) rk_w[v][pref_w[v][i]] = i;
    vector<int> match_m(n + 1), match_w(n + 1), nxt(n + 1);
    queue<int> q;
    for (int u = 1; u <= n; ++u) q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        int v = pref_m[u][nxt[u]++];
        // 接收方始终保留当前最优选择，被拒的一方继续尝试下一志愿。
        if (!match_w[v]) {
            match_w[v] = u, match_m[u] = v;
        } else if (rk_w[v][u] < rk_w[v][match_w[v]]) {
            q.push(match_w[v]);
            match_m[match_w[v]] = 0, match_w[v] = u, match_m[u] = v;
        } else {
            q.push(u);
        }
    }
    return match_m;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
