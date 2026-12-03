#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide

void prufer_encode(const Graph& g, int code[]) {
    int n = g.n;
    if (n <= 2) return;
    static int parent[GN], order[GN], deg[GN];
    fill_n(deg + 1, n, 0);
    parent[n] = 0;
    order[0] = n;
    for (int i = 0, len = 1; i < n; ++i) {
        int u = order[i];
        for (int e = g.head[u]; e; e = g.line[e].next) {
            ++deg[u];
            int v = g.line[e].v;
            if (v == parent[u]) continue;
            parent[v] = u;
            order[len++] = v;
        }
    }
    int ptr = 1;
    while (deg[ptr] != 1) ++ptr;
    int leaf = ptr;
    for (int i = 1; i <= n - 2; ++i) {
        int v = code[i] = parent[leaf];
        --deg[leaf];
        if (--deg[v] == 1 && v < ptr) {
            leaf = v;
        } else {
            while (deg[++ptr] != 1) {}
            leaf = ptr;
        }
    }
}

void prufer_decode(int n, const int code[], Graph& g) {
    g.init(n);
    if (n <= 1) return;
    static int deg[GN];
    fill_n(deg + 1, n, 1);
    for (int i = 1; i <= n - 2; ++i) ++deg[code[i]];
    int ptr = 1;
    while (deg[ptr] != 1) ++ptr;
    int leaf = ptr;
    for (int i = 1; i <= n - 2; ++i) {
        int v = code[i];
        g.add_undirected(leaf, v);
        --deg[leaf];
        if (--deg[v] == 1 && v < ptr) {
            leaf = v;
        } else {
            while (deg[++ptr] != 1) {}
            leaf = ptr;
        }
    }
    g.add_undirected(leaf, n);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
