#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
namespace MCF {
struct CostEdge {
    int v, next;
    ll val, cost;
} line[GA]{};
int N, cnt = 1, head[GN]{};
bool neg = false;
void init(int n) {
    N = n, cnt = 1, neg = false;
    fill_n(head + 1, n, 0);
}
int add(int u, int v, ll cap, ll cost) {
    if (cap > 0 && cost < 0) neg = true;
    int id = cnt + 1;
    line[++cnt] = {v, head[u], cap, cost}, head[u] = cnt;
    line[++cnt] = {u, head[v], 0, -cost}, head[v] = cnt;
    return id;
}
// allow_stop=true 求最小费用任意流（单价 >= 0 即停）；求最大费用将边权取负
pair<ll, i128> min_cost_flow(int s, int t, ll limit = LLONG_MAX,
                             bool allow_stop = false) {
    i128 INF = (i128)1 << 120, cost = 0;
    ll flow = 0;
    static i128 h[GN], dis[GN];
    static int pre[GN];
    static char inq[GN];
    fill_n(h + 1, N, neg ? INF : 0);
    if (neg) { // 有负权边时先跑一次 SPFA 求初始势能
        fill_n(inq + 1, N, 0);
        queue<int> q;
        q.push(s), h[s] = 0, inq[s] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop(), inq[u] = 0;
            for (int i = head[u]; i; i = line[i].next) {
                auto& e = line[i];
                if (e.val > 0 && h[e.v] > h[u] + e.cost) {
                    h[e.v] = h[u] + e.cost;
                    if (!inq[e.v]) q.push(e.v), inq[e.v] = 1;
                }
            }
        }
    }
    using P = pair<i128, int>;
    while (flow < limit) {
        fill_n(dis + 1, N, INF), fill_n(pre + 1, N, 0);
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({dis[s] = 0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dis[u]) continue;
            // 势差沿路径相消，重标权后可用 Dijkstra，路径优劣不变。
            for (int i = head[u]; i; i = line[i].next) {
                auto& e = line[i];
                if (e.val <= 0) continue;
                i128 nd = d + e.cost + h[u] - h[e.v];
                if (dis[e.v] > nd) dis[e.v] = nd, pre[e.v] = i, pq.push({nd, e.v});
            }
        }
        if (!pre[t]) break;
        // 只更新可达点的势，避免把无穷大累加进去。
        for (int i = 1; i <= N; ++i)
            if (dis[i] < INF) h[i] += dis[i];
        if (allow_stop && h[t] >= 0) break;
        ll add = limit - flow;
        for (int v = t; v != s; v = line[pre[v] ^ 1].v)
            add = min(add, line[pre[v]].val);
        for (int v = t; v != s; v = line[pre[v] ^ 1].v)
            line[pre[v]].val -= add, line[pre[v] ^ 1].val += add,
                neg |= line[pre[v] ^ 1].cost < 0;
        flow += add, cost += (i128)add * h[t];
    }
    return {flow, cost};
}
} // namespace MCF
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
