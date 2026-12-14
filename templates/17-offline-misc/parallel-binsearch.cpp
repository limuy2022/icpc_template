#include <bits/stdc++.h>
using namespace std;
// 整体二分（离线区间第 k 小，支持带修：type=0 为修改 (pos, val, delta)，type=1 为查询 (l, r, k, id)）
struct PBOp {
    int type, a, b, c, id;
};
vector<int> parallel_binsearch(int n, int q_cnt, int lo_v, int hi_v, vector<PBOp> ops) {
    constexpr int PB_N = 200005, PB_M = 600005;
    static int bit[PB_N];
    static PBOp tmp[PB_M];
    fill_n(bit + 1, n, 0);
    vector<int> ans(q_cnt);
    auto add = [&](int x, int v) {
        for (; x <= n; x += x & -x) bit[x] += v;
    };
    auto sum = [&](int x) {
        int r = 0;
        for (; x > 0; x -= x & -x) r += bit[x];
        return r;
    };
    auto solve = [&](auto&& self, int lv, int rv, int l, int r) -> void {
        if (l == r) return;
        if (lv == rv) {
            for (int i = l; i < r; i++)
                if (ops[i].type) ans[ops[i].id] = lv;
            return;
        }
        int mid = lv + ((0LL + rv - lv) >> 1), a = l, b = r;
        // 共用缓冲区，两端分别写入。右半倒序拷回，保留操作时间顺序。
        for (int i = l; i < r; i++) {
            auto op = ops[i];
            if (!op.type) {
                if (op.b <= mid)
                    add(op.a, op.c), tmp[a++] = op;
                else
                    tmp[--b] = op;
            } else {
                int cnt = sum(op.b) - sum(op.a - 1);
                if (op.c <= cnt)
                    tmp[a++] = op;
                else
                    op.c -= cnt, tmp[--b] = op;
            }
        }
        for (int i = l; i < a; i++)
            if (!tmp[i].type) add(tmp[i].a, -tmp[i].c);
        copy(tmp + l, tmp + a, ops.begin() + l);
        reverse_copy(tmp + a, tmp + r, ops.begin() + a);
        self(self, lv, mid, l, a), self(self, mid + 1, rv, a, r);
    };
    solve(solve, lo_v, hi_v, 0, ops.size());
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
