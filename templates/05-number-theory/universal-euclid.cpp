#include <bits/stdc++.h>
using namespace std;
// 万能欧几里得（幺半群通用模板，模 P）：同时求 sum y, sum x*y, sum y^2
// 其中 y = floor((p*x + r) / q)，x = 1..n（p, r >= 0, q > 0）
constexpr long long UE_MOD = 998244353;
struct UENode {
    long long cx = 0, cy = 0, sy = 0, sxy = 0, sy2 = 0;
    UENode operator*(const UENode& b) const {
        UENode r;
        r.cx = (cx + b.cx) % UE_MOD, r.cy = (cy + b.cy) % UE_MOD;
        r.sy = (sy + b.sy + cy * b.cx) % UE_MOD;
        r.sy2 =
            (sy2 + b.sy2 + 2 * cy * b.sy % UE_MOD + cy * cy % UE_MOD * b.cx) % UE_MOD;
        r.sxy = (sxy + b.sxy + cx * b.sy % UE_MOD +
                 cy * (b.cx * (b.cx + 1) / 2 % UE_MOD + cx * b.cx % UE_MOD)) %
                UE_MOD;
        return r;
    }
};
UENode ue_pow(UENode a, long long e) {
    UENode r;
    for (; e; e >>= 1, a = a * a)
        if (e & 1) r = r * a;
    return r;
}
UENode universal_euclid(long long p, long long q, long long r, long long n, UENode U,
                        UENode R) {
    if (n <= 0) return {};
    if (r >= q) return ue_pow(U, r / q) * universal_euclid(p, q, r % q, n, U, R);
    // 斜率的整数部分使每个横步多出固定数量的纵步。
    if (p >= q) return universal_euclid(p % q, q, r, n, U, ue_pow(U, p / q) * R);
    long long m = (long long)(((__int128)p * n + r) / q);
    if (m == 0) return ue_pow(R, n);
    long long cnt = n - (long long)(((__int128)q * m - r - 1) / p);
    return ue_pow(R, (q - r - 1) / p) * U *
           universal_euclid(q, p, (q - r - 1) % p, m - 1, R, U) * ue_pow(R, cnt);
}
// 便捷入口：返回 {sum_{x=1..n} y, sum x*y, sum y^2} mod UE_MOD
UENode ue_floor_sums(long long n, long long p, long long q, long long r) {
    UENode U, R;
    U.cy = 1, R.cx = 1;
    return universal_euclid(p, q, r, n, U, R);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
