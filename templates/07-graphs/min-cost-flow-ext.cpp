#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../02-common/forward-star.cpp"
#include "min-cost-flow.cpp"
#endif // PDF: endhide
// 上下界最小费用流 & 含负费用环最小费用流（复用 mcf_*；点号 1..n，需 GN >= n + 3）
int bmcf_n, bmcf_SS, bmcf_TT;
ll bmcf_bal[GN];
i128 bmcf_base;
void bmcf_init(int n) {
    bmcf_n = n, bmcf_SS = n + 1, bmcf_TT = n + 2, bmcf_base = 0;
    fill_n(bmcf_bal + 1, n, 0);
    mcf_init(n + 2);
}
// 加边 u->v，容量 [lo, hi]，单价 cost（允许负环：负权边自动预满流并建正权退流边）
void bmcf_add(int u, int v, ll lo, ll hi, ll cost) {
    bmcf_bal[u] -= lo, bmcf_bal[v] += lo, bmcf_base += (i128)lo * cost;
    ll rem = hi - lo;
    if (rem <= 0) return;
    if (cost >= 0)
        mcf_add(u, v, rem, cost);
    else { // 负权边强制满流，反建正权退流边，彻底消除初始负权边与负环
        bmcf_bal[u] -= rem, bmcf_bal[v] += rem, bmcf_base += (i128)rem * cost;
        mcf_add(v, u, rem, -cost);
    }
}
// 无源汇上下界（及负环）最小费用可行流；返回 {是否可行, 最小费用}
pair<bool, i128> bmcf_feasible() {
    ll need = 0;
    for (int i = 1; i <= bmcf_n; ++i)
        if (bmcf_bal[i] > 0)
            mcf_add(bmcf_SS, i, bmcf_bal[i], 0), need += bmcf_bal[i];
        else if (bmcf_bal[i] < 0)
            mcf_add(i, bmcf_TT, -bmcf_bal[i], 0);
    auto [f, c] = min_cost_flow(bmcf_SS, bmcf_TT);
    return {f == need, bmcf_base + c};
}
// 有源汇上下界（或含负环）最小费用最大流；无可行流返回 {-1, 0}
pair<ll, i128> bmcf_solve(int s, int t) {
    int ts = mcf_add(t, s, LLONG_MAX / 4, 0);
    auto [ok, c1] = bmcf_feasible();
    if (!ok) return {-1, 0};
    ll base_f = mcf_line[ts ^ 1].val;
    mcf_line[ts].val = mcf_line[ts ^ 1].val = 0;
    for (int i = mcf_head[bmcf_SS]; i; i = mcf_line[i].next)
        mcf_line[i].val = mcf_line[i ^ 1].val = 0;
    for (int i = mcf_head[bmcf_TT]; i; i = mcf_line[i].next)
        mcf_line[i].val = mcf_line[i ^ 1].val = 0;
    mcf_neg = true; // 第一阶段残量图含正残量负权反向边（无负环），须首轮 SPFA 重算势能
    auto [f2, c2] = min_cost_flow(s, t);
    return {base_f + f2, c1 + c2};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
