#include <bits/stdc++.h>
using namespace std;
namespace BF {
// 上下界网络流（无源汇可行流 / 有源汇最大流与最小流，1-based）
constexpr int BF_N = 1005, BF_M = 40005;
constexpr long long BF_INF = 1LL << 60;
int N, SS, TT, hd[BF_N], cur[BF_N], dep[BF_N], to[BF_M], nx[BF_M], ec;
long long cap[BF_M], bal[BF_N];
bool bad;
void init(int n) {
    N = n, SS = n + 1, TT = n + 2, ec = 0, bad = false;
    fill_n(hd + 1, n + 2, -1), fill_n(bal + 1, n, 0);
}
void raw(int u, int v, long long c) {
    to[ec] = v, cap[ec] = c, nx[ec] = hd[u], hd[u] = ec++;
    to[ec] = u, cap[ec] = 0, nx[ec] = hd[v], hd[v] = ec++;
}
// 先固定每条边的下界，剩余容量为上界减下界，差额记入 bal。
int add(int u, int v, long long lo, long long hi) {
    if (lo > hi) return bad = true, -1;
    bal[u] -= lo, bal[v] += lo;
    int id = ec;
    return raw(u, v, hi - lo), id;
}
bool bfs(int s, int t) {
    fill_n(dep + 1, N + 2, -1);
    queue<int> q;
    dep[s] = 0, q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = hd[u]; i != -1; i = nx[i])
            if (cap[i] > 0 && dep[to[i]] == -1) dep[to[i]] = dep[u] + 1, q.push(to[i]);
    }
    return dep[t] != -1;
}
long long dfs(int u, int t, long long f) {
    if (u == t || !f) return f;
    long long ret = 0;
    for (int& i = cur[u]; i != -1; i = nx[i]) {
        int v = to[i];
        if (dep[v] != dep[u] + 1 || cap[i] <= 0) continue;
        long long d = dfs(v, t, min(f, cap[i]));
        if (!d) continue;
        cap[i] -= d, cap[i ^ 1] += d, ret += d, f -= d;
        if (!f) break;
    }
    return ret;
}
long long flow(int s, int t, long long lim = BF_INF) {
    if (s == t) return 0;
    long long ans = 0;
    while (ans < lim && bfs(s, t)) {
        copy(hd + 1, hd + N + 3, cur + 1);
        ans += dfs(s, t, lim - ans);
    }
    return ans;
}
bool feasible() {
    if (bad) return false;
    long long need = 0;
    // 下界产生净流入的点还需向外送流，由超级源点补入。
    for (int i = 1; i <= N; ++i)
        if (bal[i] > 0)
            raw(SS, i, bal[i]), need += bal[i];
        else if (bal[i] < 0)
            raw(i, TT, -bal[i]);
    return flow(SS, TT) == need;
}
// is_min = false 求有源汇上下界最大流，true 求最小流；无解返回 -1
long long solve(int s, int t, bool is_min = false) {
    int ts = ec;
    raw(t, s, BF_INF);
    if (!feasible()) return -1;
    long long base = cap[ts ^ 1];
    cap[ts] = cap[ts ^ 1] = 0;
    // 第二阶段要屏蔽辅助边的残量，防止经超级点绕路。
    for (int i = hd[SS]; i != -1; i = nx[i]) cap[i] = cap[i ^ 1] = 0;
    for (int i = hd[TT]; i != -1; i = nx[i]) cap[i] = cap[i ^ 1] = 0;
    return is_min ? base - flow(t, s, base) : base + flow(s, t);
}
} // namespace BF
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
