#include <bits/stdc++.h>
using namespace std;
// 左偏树（小根可并堆，1-based）
constexpr int LT_N = 200005;
long long lt_val[LT_N];
int lt_ls[LT_N], lt_rs[LT_N], lt_dist[LT_N], lt_fa[LT_N];
bool lt_del[LT_N];
void lt_init(int n, const long long* a) {
    for (int i = 1; i <= n; ++i) {
        lt_val[i] = a[i], lt_fa[i] = i;
        lt_ls[i] = lt_rs[i] = lt_dist[i] = 0, lt_del[i] = false;
    }
}
int lt_find(int x) {
    return lt_fa[x] == x ? x : lt_fa[x] = lt_find(lt_fa[x]);
}
int lt_merge(int x, int y) {
    if (!x || !y) return x | y;
    if (lt_val[x] > lt_val[y] || (lt_val[x] == lt_val[y] && x > y)) swap(x, y);
    lt_rs[x] = lt_merge(lt_rs[x], y);
    if (lt_dist[lt_ls[x]] < lt_dist[lt_rs[x]]) swap(lt_ls[x], lt_rs[x]);
    lt_dist[x] = lt_dist[lt_rs[x]] + 1;
    lt_fa[lt_ls[x]] = lt_fa[lt_rs[x]] = lt_fa[x] = x;
    return x;
}
void lt_unite(int x, int y) {
    if (lt_del[x] || lt_del[y]) return;
    x = lt_find(x), y = lt_find(y);
    if (x != y) lt_merge(x, y);
}
pair<long long, int> lt_pop(int x) {
    if (lt_del[x]) return {0, -1};
    x = lt_find(x), lt_del[x] = true;
    int nr = lt_merge(lt_ls[x], lt_rs[x]);
    lt_fa[lt_ls[x]] = lt_fa[lt_rs[x]] = lt_fa[x] = nr;
    lt_ls[x] = lt_rs[x] = lt_dist[x] = 0;
    return {lt_val[x], x};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
