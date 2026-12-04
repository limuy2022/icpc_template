#include <bits/stdc++.h>
using namespace std;
// 高性能束搜索：开放定址时间戳去重 + nth_element O(M) 筛选 + 轻量回溯池
struct BeamNode {
    long long score; // 估价（当前分 + 未来潜力），越大越优
    uint64_t hash; // 供 expand 做增量 Zobrist 哈希（不用可删）
    int trace_id, state;
};
struct BeamTrace {
    int parent, move; // 历史池仅存父下标与动作，不存大状态
};
// expand(u, push) 调用 push(next_score, next_hash, move_id, next_state)
// max_branch 为单状态最大后继数，哈希表按 >= 2*width*max_branch 取 2 的幂防满表死循环
template <class Expand>
pair<long long, vector<int>> beam_search(BeamNode init, int steps, int width,
                                         Expand expand, int max_branch = 8) {
    int ht_sz = 1;
    while (ht_sz < width * max_branch * 2) ht_sz <<= 1;
    int mask = ht_sz - 1, stamp = 0;
    // ht_vis[s]==stamp 表示槽位本层已占，换层只需 ++stamp 即 O(1) 清空
    vector<uint64_t> ht_key(ht_sz);
    vector<int> ht_vis(ht_sz), ht_idx(ht_sz), ord, cand_par, cand_mv;
    vector<BeamTrace> trace = {{-1, -1}};
    vector<BeamNode> cur = {init}, cand;
    trace.reserve((size_t)steps * width + 1);
    int cap = width * max_branch;
    cand.reserve(cap), cand_par.reserve(cap), cand_mv.reserve(cap);
    cur[0].trace_id = 0;
    for (int step = 0; step < steps && !cur.empty(); ++step) {
        ++stamp, cand.clear(), cand_par.clear(), cand_mv.clear();
        for (const auto& u : cur) {
            expand(u, [&](long long sc, uint64_t h, int mv, int st) {
                int s = (int)(h & mask); // 线性探测找空位或同哈希槽位
                while (ht_vis[s] == stamp && ht_key[s] != h) s = (s + 1) & mask;
                if (ht_vis[s] == stamp) { // 已存在同哈希状态：只保留更高分
                    int id = ht_idx[s];
                    if (sc > cand[id].score)
                        cand[id] = {sc, h, 0, st}, cand_par[id] = u.trace_id,
                        cand_mv[id] = mv;
                    return;
                }
                ht_vis[s] = stamp, ht_key[s] = h, ht_idx[s] = (int)cand.size();
                cand.push_back({sc, h, 0, st});
                cand_par.push_back(u.trace_id), cand_mv.push_back(mv);
            });
        }
        if (cand.empty()) break;
        // 对下标数组 ord 做 nth_element，O(M) 挑前 width 名且避免搬运大 state
        int keep = min(width, (int)cand.size());
        ord.resize(cand.size()), iota(ord.begin(), ord.end(), 0);
        auto cmp = [&](int a, int b) { return cand[a].score > cand[b].score; };
        if (keep < (int)ord.size())
            nth_element(ord.begin(), ord.begin() + keep, ord.end(), cmp);
        cur.clear();
        for (int i = 0; i < keep; ++i) {
            int id = ord[i];
            cand[id].trace_id = (int)trace.size();
            trace.push_back({cand_par[id], cand_mv[id]});
            cur.push_back(cand[id]);
        }
    }
    if (cur.empty()) return {LLONG_MIN, {}};
    auto best =
        max_element(cur.begin(), cur.end(), [](const BeamNode& a, const BeamNode& b) {
            return a.score < b.score;
        });
    vector<int> ops; // 沿 trace_id 逆向回溯完整操作序列
    for (int u = best->trace_id; trace[u].parent != -1; u = trace[u].parent)
        ops.push_back(trace[u].move);
    reverse(ops.begin(), ops.end());
    return {best->score, ops};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
