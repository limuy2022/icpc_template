#include <bits/stdc++.h>
using namespace std;
constexpr int DSU_N = 200005;
int dsu_fa[DSU_N], dsu_sz[DSU_N];
void dsu_init(int n) {
    iota(dsu_fa + 1, dsu_fa + n + 1, 1);
    fill_n(dsu_sz + 1, n, 1);
}
int dsu_find(int x) {
    return dsu_fa[x] == x ? x : dsu_fa[x] = dsu_find(dsu_fa[x]);
}
bool unite(int a, int b) {
    a = dsu_find(a);
    b = dsu_find(b);
    if (a == b) return false;
    if (dsu_sz[a] < dsu_sz[b]) swap(a, b);
    dsu_fa[b] = a;
    dsu_sz[a] += dsu_sz[b];
    return true;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
