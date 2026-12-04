#include <bits/stdc++.h>
using namespace std;
// 束搜索（Beam Search）通用框架：多阶段决策最大化得分 + 哈希去重 + 路径回溯
struct BeamNode {
    long long score; // 估价函数（当前分 + 启发式未来潜力），越大越优
    uint64_t hash; // 状态哈希，防止等价状态占满束宽
    int parent; // 在历史池中的父节点下标（-1 为根）
    int move; // 从父节点转移过来的动作编号
    int state; // 示例状态（实际题目可换成结构体/数组下标）
};
// expand(node, push_next) 由题目提供：把 node 的合法后继写入 push_next(next_node)
template <class Expand>
pair<long long, vector<int>> beam_search(BeamNode init, int steps, int width,
                                         Expand expand) {
    vector<BeamNode> pool = {init};
    vector<int> cur = {0};
    for (int step = 0; step < steps && !cur.empty(); ++step) {
        vector<BeamNode> cand;
        cand.reserve(cur.size() * 8);
        for (int idx : cur) {
            expand(pool[idx], [&](BeamNode nxt) {
                nxt.parent = idx;
                cand.push_back(nxt);
            });
        }
        if (cand.empty()) break;
        // 按 score 降序，若只需前 width 个且不去重可用 nth_element
        sort(cand.begin(), cand.end(),
             [](const BeamNode& a, const BeamNode& b) { return a.score > b.score; });
        unordered_set<uint64_t> seen;
        seen.reserve(width * 2);
        cur.clear();
        for (const auto& nd : cand) {
            if (!seen.insert(nd.hash).second) continue;
            cur.push_back((int)pool.size());
            pool.push_back(nd);
            if ((int)cur.size() == width) break;
        }
    }
    if (cur.empty()) return {LLONG_MIN, {}};
    int best_idx = cur[0];
    vector<int> ops;
    for (int u = best_idx; pool[u].parent != -1; u = pool[u].parent)
        ops.push_back(pool[u].move);
    reverse(ops.begin(), ops.end());
    return {pool[best_idx].score, ops};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
