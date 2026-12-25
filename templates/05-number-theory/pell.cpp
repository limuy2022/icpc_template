#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
// 返回最小正整数解 {x, y}，超出 i128 返回 {-1, -1}
pair<i128, i128> pell(ll D) {
    if (D <= 1) return {-1, -1};
    ll a0 = (ll)sqrtl((long double)D);
    while ((i128)(a0 + 1) * (a0 + 1) <= D) ++a0;
    while ((i128)a0 * a0 > D) --a0;
    if ((i128)a0 * a0 == D) return {-1, -1}; // 完全平方数无正整数解
    ll P = 0, Q = 1, a = a0;
    i128 p0 = 0, p1 = 1, q0 = 1, q1 = 0;
    i128 LIM = (i128)(((u128)1 << 127) - 1);
    bool pos = false;
    while (true) {
        // 先用除法检查下一项是否越界，再做乘加。
        if (p1 > (LIM - p0) / a || q1 > (LIM - q0) / a) return {-1, -1};
        i128 p = a * p1 + p0, q = a * q1 + q0;
        P = a * Q - P;
        Q = (D - P * P) / Q;
        a = (a0 + P) / Q;
        if (pos && Q == 1) return {p, q};
        p0 = p1, p1 = p, q0 = q1, q1 = q;
        pos = !pos;
    }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
