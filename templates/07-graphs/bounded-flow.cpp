#include <bits/stdc++.h>
using namespace std;
// 上下界网络流（无源汇可行流 / 有源汇最大流与最小流，1-based）
constexpr int BF_N = 1005, BF_M = 40005;
constexpr long long BF_INF = 1LL << 60;
int bf_n, bf_SS, bf_TT, bf_hd[BF_N], bf_cur[BF_N], bf_dep[BF_N], bf_to[BF_M],
    bf_nx[BF_M], bf_ec;
long long bf_cap[BF_M], bf_bal[BF_N];
void bf_init(int n) {
    bf_n = n, bf_SS = n + 1, bf_TT = n + 2, bf_ec = 0;
    fill_n(bf_hd + 1, n + 2, -1), fill_n(bf_bal + 1, n, 0);
}
void bf_raw(int u, int v, long long c) {
    bf_to[bf_ec] = v, bf_cap[bf_ec] = c, bf_nx[bf_ec] = bf_hd[u], bf_hd[u] = bf_ec++;
    bf_to[bf_ec] = u, bf_cap[bf_ec] = 0, bf_nx[bf_ec] = bf_hd[v], bf_hd[v] = bf_ec++;
}
int bf_add(int u, int v, long long lo, long long hi) {
    bf_bal[u] -= lo, bf_bal[v] += lo;
    int id = bf_ec;
    bf_raw(u, v, hi - lo);
    return id;
}
bool bf_bfs(int s, int t) {
    fill_n(bf_dep + 1, bf_n + 2, -1);
    queue<int> q;
    bf_dep[s] = 0, q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = bf_hd[u]; i != -1; i = bf_nx[i])
            if (bf_cap[i] > 0 && bf_dep[bf_to[i]] == -1)
                bf_dep[bf_to[i]] = bf_dep[u] + 1, q.push(bf_to[i]);
    }
    return bf_dep[t] != -1;
}
long long bf_dfs(int u, int t, long long f) {
    if (u == t || !f) return f;
    long long ret = 0;
    for (int& i = bf_cur[u]; i != -1; i = bf_nx[i]) {
        int v = bf_to[i];
        if (bf_dep[v] == bf_dep[u] + 1 && bf_cap[i] > 0) {
            long long d = bf_dfs(v, t, min(f, bf_cap[i]));
            if (d) {
                bf_cap[i] -= d, bf_cap[i ^ 1] += d, ret += d, f -= d;
                if (!f) break;
            }
        }
    }
    return ret;
}
long long bf_flow(int s, int t) {
    long long ans = 0;
    while (bf_bfs(s, t)) {
        copy(bf_hd + 1, bf_hd + bf_n + 3, bf_cur + 1);
        ans += bf_dfs(s, t, BF_INF);
    }
    return ans;
}
bool bf_feasible() {
    long long need = 0;
    for (int i = 1; i <= bf_n; ++i) {
        if (bf_bal[i] > 0)
            bf_raw(bf_SS, i, bf_bal[i]), need += bf_bal[i];
        else if (bf_bal[i] < 0)
            bf_raw(i, bf_TT, -bf_bal[i]);
    }
    return bf_flow(bf_SS, bf_TT) == need;
}
// is_min = false 求有源汇上下界最大流，true 求最小流；无解返回 -1
long long bf_solve(int s, int t, bool is_min = false) {
    int ts = bf_ec;
    bf_raw(t, s, BF_INF);
    if (!bf_feasible()) return -1;
    long long base = bf_cap[ts ^ 1];
    bf_cap[ts] = bf_cap[ts ^ 1] = 0;
    for (int i = bf_hd[bf_SS]; i != -1; i = bf_nx[i]) bf_cap[i] = bf_cap[i ^ 1] = 0;
    for (int i = bf_hd[bf_TT]; i != -1; i = bf_nx[i]) bf_cap[i] = bf_cap[i ^ 1] = 0;
    return is_min ? base - bf_flow(t, s) : base + bf_flow(s, t);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
