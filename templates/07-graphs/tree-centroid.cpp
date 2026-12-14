#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
int centroid[2];
int tree_centroids(const Graph& g) {
    int n = g.n;
    if (n == 0) return 0;
    static int parent[GN], size[GN], order[GN];
    fill_n(size + 1, n, 1);
    int found = 0;
    int used = 1;
    order[0] = 1;
    parent[1] = 1;
    for (int i = 0; i < used; ++i) {
        int u = order[i];
        for (int id = g.head[u]; id; id = g.line[id].next) {
            int v = g.line[id].v;
            if (v == parent[u]) continue;
            parent[v] = u;
            order[used++] = v;
        }
    }
    // 逆序求子树大小，删点后还要计入父方向剩下的那一块。
    for (int i = used - 1; i >= 0; --i) {
        int u = order[i], largest = 0;
        for (int id = g.head[u]; id; id = g.line[id].next) {
            int v = g.line[id].v;
            if (parent[v] != u) continue;
            size[u] += size[v];
            largest = max(largest, size[v]);
        }
        largest = max(largest, n - size[u]);
        if (largest <= n / 2) centroid[found++] = u;
    }
    return found;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
