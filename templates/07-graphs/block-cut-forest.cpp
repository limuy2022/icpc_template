#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "undirected-cuts.cpp"
#endif // PDF: endhide
void block_cut_forest(const Graph& g, Graph& forest) {
    forest.init(g.n + CUT::bc);
    // 每个点双分量新建一个方点，割点可同时连接多个方点。
    for (int i = 0; i < CUT::bc; ++i)
        for (int j = CUT::off[i]; j < CUT::off[i + 1]; ++j)
            forest.add_undirected(CUT::ver[j], g.n + i + 1);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
