#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "undirected-cuts.cpp"
#endif // PDF: endhide
int ebcc_id[GN];
int edge_bcc(const Graph& g) {
    fill_n(ebcc_id + 1, g.n, -1);
    static int stack[GN];
    int total = 0;
    // 去掉桥后，每次从未访问点出发能到达的点构成一个边双分量。
    for (int root = 1; root <= g.n; ++root)
        if (ebcc_id[root] == -1) {
            int size = 1;
            stack[0] = root;
            ebcc_id[root] = ++total;
            while (size) {
                int u = stack[--size];
                for (int arc = g.head[u]; arc; arc = g.line[arc].next) {
                    int v = g.line[arc].v, id = (arc + 1) / 2;
                    if (CUT::bridge[id] || ebcc_id[v] != -1) continue;
                    ebcc_id[v] = total;
                    stack[size++] = v;
                }
            }
        }
    return total;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
