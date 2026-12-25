#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#include "miller-rabin.cpp"
#include "pollard-rho.cpp"
#include "bsgs.cpp"
#endif // PDF: endhide
// 高次剩余：求 x^k == a (mod p)（p 为奇素数），无解返回 -1
ll kth_residue(ll k, ll a, ll p) {
    a = norm(a, p);
    if (k < 0) return -1;
    if (k == 0) return a == 1 ? 1 : -1;
    if (a == 0) return 0;
    vector<u64> fac;
    factor((u64)(p - 1), fac);
    sort(fac.begin(), fac.end());
    fac.erase(unique(fac.begin(), fac.end()), fac.end());
    ll g = 2;
    // 对 p-1 的每个不同质因子 q 检验，排除阶整除 (p-1)/q 的候选。
    for (;; ++g) {
        bool ok = true;
        for (u64 q : fac)
            if (pow_mod(g, (p - 1) / (ll)q, p) == 1) {
                ok = false;
                break;
            }
        if (ok) break;
    }
    // 写成 x=g^c 后，只需解 (g^k)^c=a。
    ll c = bsgs_coprime(pow_mod(g, k, p), a, p);
    return c == -1 ? -1 : pow_mod(g, c, p);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
