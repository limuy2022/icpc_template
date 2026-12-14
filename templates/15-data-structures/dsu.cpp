#include <bits/stdc++.h>
using namespace std;
namespace DSU {
constexpr int DSU_N = 200005;
int fa[DSU_N], sz[DSU_N];
void init(int n) {
    iota(fa + 1, fa + n + 1, 1);
    fill_n(sz + 1, n, 1);
}
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return false;
    // 小树挂到大树，每次增加深度时，所在集合大小至少翻倍。
    if (sz[a] < sz[b]) swap(a, b);
    fa[b] = a;
    sz[a] += sz[b];
    return true;
}
} // namespace DSU
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
