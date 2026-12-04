#include <bits/stdc++.h>
using namespace std;
// 动态 DP（广义 (max, +) 2x2 矩阵线段树：支持单点修改点权 + 查询链上最大权独立集，1-based）
constexpr int DDP_N = 100005;
constexpr long long DDP_NEG = -(1LL << 55);
struct Mat2 {
    long long a[2][2];
    Mat2 operator*(const Mat2& o) const {
        Mat2 r;
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j)
                r.a[i][j] = max(a[i][0] + o.a[0][j], a[i][1] + o.a[1][j]);
        return r;
    }
};
Mat2 ddp_t[DDP_N << 2];
Mat2 ddp_leaf(long long w) {
    return {{{0, 0}, {w, DDP_NEG}}}; // 行 0=不选, 1=选；从右向左乘
}
void ddp_build(int u, int l, int r, const long long* w) {
    if (l == r) return void(ddp_t[u] = ddp_leaf(w[l]));
    int mid = (l + r) >> 1;
    ddp_build(u << 1, l, mid, w), ddp_build(u << 1 | 1, mid + 1, r, w);
    ddp_t[u] = ddp_t[u << 1] * ddp_t[u << 1 | 1];
}
void ddp_update(int u, int l, int r, int pos, long long w) {
    if (l == r) return void(ddp_t[u] = ddp_leaf(w));
    int mid = (l + r) >> 1;
    if (pos <= mid)
        ddp_update(u << 1, l, mid, pos, w);
    else
        ddp_update(u << 1 | 1, mid + 1, r, pos, w);
    ddp_t[u] = ddp_t[u << 1] * ddp_t[u << 1 | 1];
}
long long ddp_query_all() {
    auto& m = ddp_t[1].a;
    return max({m[0][0], m[0][1], m[1][0], m[1][1]});
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
