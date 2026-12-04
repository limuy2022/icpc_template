#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "hld.cpp"
#endif // PDF: endhide
// 虚树构建：先对原树跑 build_hld(g, 1)，输入关键点集 keys，返回虚树有向边 (fa -> v)
// 及虚树点集 nodes（首元素 nodes[0] 为虚树根）
pair<vector<int>, vector<pair<int, int>>> build_virtual_tree(vector<int> keys) {
    if (keys.empty()) return {{}, {}};
    auto by_dfn = [](int a, int b) { return pos[a] < pos[b]; };
    sort(keys.begin(), keys.end(), by_dfn);
    int k = (int)keys.size();
    for (int i = 0; i + 1 < k; ++i) keys.push_back(hld_lca(keys[i], keys[i + 1]));
    sort(keys.begin(), keys.end(), by_dfn);
    keys.erase(unique(keys.begin(), keys.end()), keys.end());
    vector<pair<int, int>> edges;
    edges.reserve(keys.size());
    for (int i = 1; i < (int)keys.size(); ++i)
        edges.push_back({hld_lca(keys[i - 1], keys[i]), keys[i]});
    return {keys, edges};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
