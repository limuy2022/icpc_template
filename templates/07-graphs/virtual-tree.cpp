#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "hld.cpp"
#endif // PDF: endhide
// 虚树构建：先跑 HLD::build_hld(g)，输入 keys，返回父子边
// 及虚树点集 nodes（首元素 nodes[0] 为虚树根）
pair<vector<int>, vector<pair<int, int>>> build_virtual_tree(vector<int> keys) {
    if (keys.empty()) return {{}, {}};
    auto by_dfn = [](int a, int b) { return HLD::pos[a] < HLD::pos[b]; };
    sort(keys.begin(), keys.end(), by_dfn);
    int k = (int)keys.size();
    // 按 DFS 序相邻的关键点两两补 LCA，就能补齐所有分叉点。
    for (int i = 0; i + 1 < k; ++i) keys.push_back(HLD::lca(keys[i], keys[i + 1]));
    sort(keys.begin(), keys.end(), by_dfn);
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    vector<pair<int, int>> edges;
    edges.reserve(keys.size());
    for (int i = 1; i < (int)keys.size(); ++i)
        edges.push_back({HLD::lca(keys[i - 1], keys[i]), keys[i]});
    return {keys, edges};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
