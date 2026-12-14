#include <bits/stdc++.h>
using namespace std;
// CDQ 分治（三维偏序）：对每个元素求满足 a_j <= a_i, b_j <= b_i, c_j <= c_i 的 j 的个数（含自身减 1）
struct CDQItem {
    int b, c, w, ans, id;
};
constexpr int CDQ_N = 200005;
void cdq_3d(const array<int, 3> pts[], int n, int max_c, int res[]) {
    static int ord[CDQ_N], id[CDQ_N], bit[CDQ_N];
    static CDQItem items[CDQ_N], tmp[CDQ_N];
    iota(ord, ord + n, 0);
    sort(ord, ord + n, [&](int i, int j) { return pts[i] < pts[j]; });
    int m = 0;
    // 相同三元组共用编号，归并改变顺序后仍可线性还原。
    for (int i = 0; i < n; i++) {
        int j = ord[i];
        if (!i || pts[j] != pts[ord[i - 1]]) {
            items[m] = {pts[j][1], pts[j][2], 0, 0, m};
            ++m;
        }
        ++items[m - 1].w, id[j] = m - 1;
    }
    fill_n(bit + 1, max_c, 0);
    auto add = [&](int x, int v) {
        for (; x <= max_c; x += x & -x) bit[x] += v;
    };
    auto sum = [&](int x) {
        int r = 0;
        for (; x > 0; x -= x & -x) r += bit[x];
        return r;
    };
    function<void(int, int)> solve = [&](int l, int r) {
        if (r - l <= 1) return;
        int mid = (l + r) >> 1;
        solve(l, mid), solve(mid, r);
        int t = l;
        int i = l, j = mid;
        // 第一维已排序，归并时按第二维加入左点，用树状数组查第三维前缀。
        while (i < mid && j < r) {
            if (items[i].b <= items[j].b) {
                add(items[i].c, items[i].w);
                tmp[t++] = items[i++];
            } else {
                items[j].ans += sum(items[j].c);
                tmp[t++] = items[j++];
            }
        }
        while (j < r) {
            items[j].ans += sum(items[j].c);
            tmp[t++] = items[j++];
        }
        // 只撤销本轮加入的贡献，避免影响其他递归区间。
        for (int k = l; k < i; ++k) add(items[k].c, -items[k].w);
        while (i < mid) tmp[t++] = items[i++];
        copy(tmp + l, tmp + r, items + l);
    };
    solve(0, m);
    for (int i = 0; i < m; i++) ord[items[i].id] = items[i].ans + items[i].w - 1;
    for (int i = 0; i < n; i++) res[i] = ord[id[i]];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
