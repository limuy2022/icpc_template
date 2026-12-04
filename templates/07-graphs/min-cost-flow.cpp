#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
struct CostEdge {
    int v, next;
    ll val, cost;
} mcf_line[GA]{};
int mcf_n, mcf_cnt = 1, mcf_head[GN]{};
bool mcf_neg = false;
void mcf_init(int n) {
    mcf_n = n, mcf_cnt = 1, mcf_neg = false;
    fill_n(mcf_head + 1, n, 0);
}
int mcf_add(int u, int v, ll cap, ll cost) {
    if (cap > 0 && cost < 0) mcf_neg = true;
    int id = mcf_cnt + 1;
    mcf_line[++mcf_cnt] = {v, mcf_head[u], cap, cost}, mcf_head[u] = mcf_cnt;
    mcf_line[++mcf_cnt] = {u, mcf_head[v], 0, -cost}, mcf_head[v] = mcf_cnt;
    return id;
}
// allow_stop=true 求最小费用任意流（单价 >= 0 即停）；求最大费用将边权取负
pair<ll, i128> min_cost_flow(int s, int t, ll limit = LLONG_MAX,
                             bool allow_stop = false) {
    ll INF = LLONG_MAX / 4, flow = 0;
    i128 cost = 0;
    static ll h[GN], dis[GN];
    static int pre[GN];
    static char inq[GN];
    fill_n(h + 1, mcf_n, mcf_neg ? INF : 0);
    if (mcf_neg) { // 有负权边时先跑一次 SPFA 求初始势能
        fill_n(inq + 1, mcf_n, 0);
        queue<int> q;
        q.push(s), h[s] = 0, inq[s] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop(), inq[u] = 0;
            for (int i = mcf_head[u]; i; i = mcf_line[i].next) {
                auto& e = mcf_line[i];
                if (e.val > 0 && h[e.v] > h[u] + e.cost) {
                    h[e.v] = h[u] + e.cost;
                    if (!inq[e.v]) q.push(e.v), inq[e.v] = 1;
                }
            }
        }
    }
    using P = pair<ll, int>;
    while (flow < limit) {
        fill_n(dis + 1, mcf_n, INF), fill_n(pre + 1, mcf_n, 0);
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({dis[s] = 0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dis[u]) continue;
            for (int i = mcf_head[u]; i; i = mcf_line[i].next) {
                auto& e = mcf_line[i];
                ll nd = d + e.cost + h[u] - h[e.v];
                if (e.val > 0 && dis[e.v] > nd)
                    dis[e.v] = nd, pre[e.v] = i, pq.push({nd, e.v});
            }
        }
        if (!pre[t]) break;
        for (int i = 1; i <= mcf_n; ++i)
            if (dis[i] < INF) h[i] += dis[i];
        if (allow_stop && h[t] >= 0) break;
        ll add = limit - flow;
        for (int v = t; v != s; v = mcf_line[pre[v] ^ 1].v)
            add = min(add, mcf_line[pre[v]].val);
        for (int v = t; v != s; v = mcf_line[pre[v] ^ 1].v)
            mcf_line[pre[v]].val -= add, mcf_line[pre[v] ^ 1].val += add;
        flow += add, cost += (i128)add * h[t];
    }
    return {flow, cost};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
