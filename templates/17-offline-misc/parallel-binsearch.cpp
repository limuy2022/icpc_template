#include <bits/stdc++.h>
using namespace std;
// 整体二分（离线区间第 k 小，支持带修：type=0 为修改 (pos, val, delta)，type=1 为查询 (l, r, k, id)）
struct PBOp {
    int type, a, b, c, id;
};
vector<int> parallel_binsearch(int n, int q_cnt, int lo_v, int hi_v, vector<PBOp> ops) {
    vector<int> ans(q_cnt), bit(n + 2);
    auto add = [&](int x, int v) {
        for (; x <= n; x += x & -x) bit[x] += v;
    };
    auto sum = [&](int x) {
        int r = 0;
        for (; x > 0; x -= x & -x) r += bit[x];
        return r;
    };
    function<void(int, int, vector<PBOp>&)> solve = [&](int lv, int rv,
                                                        vector<PBOp>& cur) {
        if (cur.empty()) return;
        if (lv == rv) {
            for (auto& op : cur)
                if (op.type == 1) ans[op.id] = lv;
            return;
        }
        int mid = lv + ((rv - lv) >> 1);
        vector<PBOp> L, R;
        // 按原时间顺序分流，右半的 k 要扣掉左半值域中已有的个数。
        for (auto& op : cur) {
            if (op.type == 0) {
                if (op.b <= mid)
                    add(op.a, op.c), L.push_back(op);
                else
                    R.push_back(op);
            } else {
                int cnt = sum(op.b) - sum(op.a - 1);
                if (op.c <= cnt)
                    L.push_back(op);
                else
                    op.c -= cnt, R.push_back(op);
            }
        }
        // 递归前撤销本层修改，两个子问题都从空树状数组开始。
        for (auto& op : L)
            if (op.type == 0) add(op.a, -op.c);
        cur.clear();
        solve(lv, mid, L), solve(mid + 1, rv, R);
    };
    solve(lo_v, hi_v, ops);
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
