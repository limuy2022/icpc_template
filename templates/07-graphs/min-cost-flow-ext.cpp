#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../02-common/forward-star.cpp"
#include "min-cost-flow.cpp"
#endif // PDF: endhide
namespace BMCF {
// 上下界最小费用流 & 含负费用环最小费用流（复用 MCF；点号 1..n，需 GN >= n + 3）
int N, SS, TT;
ll bal[GN];
i128 base;
bool bad;
void init(int n) {
    N = n, SS = n + 1, TT = n + 2, base = 0, bad = false;
    fill_n(bal + 1, n, 0);
    MCF::init(n + 2);
}
// 加边 u->v，容量 [lo, hi]，单价 cost（允许负环：负权边自动预满流并建正权退流边）
void add(int u, int v, ll lo, ll hi, ll cost) {
    if (lo > hi) {
        bad = true;
        return;
    }
    bal[u] -= lo, bal[v] += lo, base += (i128)lo * cost;
    ll rem = hi - lo;
    if (rem <= 0) return;
    if (cost >= 0)
        MCF::add(u, v, rem, cost);
    else { // 负权边强制满流，反建正权退流边，彻底消除初始负权边与负环
        bal[u] -= rem, bal[v] += rem, base += (i128)rem * cost;
        MCF::add(v, u, rem, -cost);
    }
}
// 无源汇上下界（及负环）最小费用可行流；返回 {是否可行, 最小费用}
pair<bool, i128> feasible() {
    if (bad) return {false, 0};
    ll need = 0;
    for (int i = 1; i <= N; ++i)
        if (bal[i] > 0)
            MCF::add(SS, i, bal[i], 0), need += bal[i];
        else if (bal[i] < 0)
            MCF::add(i, TT, -bal[i], 0);
    auto [f, c] = MCF::min_cost_flow(SS, TT);
    return {f == need, base + c};
}
// 有源汇上下界（或含负环）最小费用最大流；无可行流返回 {-1, 0}
pair<ll, i128> solve(int s, int t) {
    int ts = MCF::add(t, s, LLONG_MAX / 4, 0);
    auto [ok, c1] = feasible();
    if (!ok) return {-1, 0};
    ll base_f = MCF::line[ts ^ 1].val;
    MCF::line[ts].val = MCF::line[ts ^ 1].val = 0;
    // 后续增广只用原图的残量边，辅助边的正反方向都要禁用。
    for (int i = MCF::head[SS]; i; i = MCF::line[i].next)
        MCF::line[i].val = MCF::line[i ^ 1].val = 0;
    for (int i = MCF::head[TT]; i; i = MCF::line[i].next)
        MCF::line[i].val = MCF::line[i ^ 1].val = 0;
    MCF::neg = true; // 第一阶段残量图含正残量负权反向边（无负环），须首轮 SPFA 重算势能
    auto [f2, c2] = MCF::min_cost_flow(s, t);
    return {base_f + f2, c1 + c2};
}
} // namespace BMCF
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
