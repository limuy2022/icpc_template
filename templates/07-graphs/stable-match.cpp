#include <bits/stdc++.h>
using namespace std;
// 稳定匹配（Gale-Shapley 延迟接受算法，O(n^2)，1-based）
// pref_m[u][0..n-1] 为男 u 的偏好序；pref_w[v][0..n-1] 为女 v 的偏好序
// 结果 match_m[1..n]（男 u 匹配的女生编号）
namespace SM {
constexpr int SM_N = 1005;
int pref_m[SM_N][SM_N], pref_w[SM_N][SM_N], rk_w[SM_N][SM_N];
int match_m[SM_N], match_w[SM_N], nxt[SM_N];
void stable_match(int n) {
    for (int v = 1; v <= n; ++v)
        for (int i = 0; i < n; ++i) rk_w[v][pref_w[v][i]] = i;
    fill_n(match_w + 1, n, 0), fill_n(nxt + 1, n, 0);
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
}
} // namespace SM
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
