#include <bits/stdc++.h>
using namespace std;
// 1. 排列/路径问题的 4 个经典局部邻域算子（均直接原地修改 p）
void op_2opt(vector<int>& p, int l, int r) { // 翻转 [l, r]，消除路径交叉
    if (l > r) swap(l, r);
    reverse(p.begin() + l, p.begin() + r + 1);
}
void op_swap(vector<int>& p, int i, int j) {
    swap(p[i], p[j]);
}
void op_relocate(vector<int>& p, int from, int to) { // 把 p[from] 移到下标 to
    if (from == to) return;
    if (from < to)
        rotate(p.begin() + from, p.begin() + from + 1, p.begin() + to + 1);
    else
        rotate(p.begin() + to, p.begin() + from, p.begin() + from + 1);
}
void op_or_opt(vector<int>& p, int l, int len, int to) { // 把长 len 片段移到新位置 to
    vector<int> seg(p.begin() + l, p.begin() + l + len);
    p.erase(p.begin() + l, p.begin() + l + len);
    p.insert(p.begin() + to, seg.begin(), seg.end());
}

// 2. 大邻域搜索 LNS（Ruin & Recreate）通用骨架：随机破坏 k 个元素 + 贪心/精确重构
// destroy(state, k, rng) 拆出待重排集合；recreate(state) 贪心或用 KM/费用流重构
// eval(state) 返回目标值（越大越优）
template <class State, class Destroy, class Recreate, class Eval>
State lns_optimize(State cur, int k, double limit_ms, Destroy destroy,
                   Recreate recreate, Eval eval) {
    mt19937 rng(random_device{}());
    auto st = chrono::steady_clock::now();
    long long best_val = eval(cur);
    State best = cur;
    for (int iter = 0;; ++iter) {
        if ((iter & 63) == 0) {
            double ms =
                chrono::duration<double, milli>(chrono::steady_clock::now() - st)
                    .count();
            if (ms >= limit_ms) break;
        }
        // 在副本上破坏和重建，候选被拒绝时原解无需回滚。
        State cand = cur;
        destroy(cand, k, rng);
        recreate(cand);
        long long v = eval(cand);
        if (v >= best_val) { // 也可配 SA 接受概率，允许短暂变差跳出局部最优
            best_val = v, best = cand;
            cur = move(cand);
        }
    }
    return best;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
