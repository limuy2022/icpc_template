#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// Berlekamp-Massey：给数列前项 s，求最短线性递推 c 使 s[i] = sum(c[j] * s[i-1-j]) (mod p)
vector<ll> berlekamp_massey(const vector<ll>& s, ll p) {
    vector<ll> cur, best;
    ll best_delta = 0;
    int best_pos = -1;
    for (int i = 0; i < (int)s.size(); ++i) {
        ll delta = norm(s[i], p);
        for (int j = 0; j < (int)cur.size(); ++j)
            delta = (delta - cur[j] * s[i - 1 - j] % p + p) % p;
        if (!delta) continue;
        if (best_pos == -1) {
            best = cur, best_delta = delta, best_pos = i;
            cur.assign(i + 1, 0);
            continue;
        }
        // 把上次保存的递推平移并按误差比缩放，抵消当前项的偏差。
        ll coef = delta * pow_mod(best_delta, p - 2, p) % p;
        vector<ll> nw(i - best_pos - 1, 0);
        nw.push_back(coef);
        for (ll x : best) nw.push_back((p - x * coef % p) % p);
        if (nw.size() < cur.size()) nw.resize(cur.size());
        for (int j = 0; j < (int)cur.size(); ++j) nw[j] = (nw[j] + cur[j]) % p;
        if (i - (int)cur.size() > best_pos - (int)best.size())
            best = cur, best_delta = delta, best_pos = i;
        cur.swap(nw);
    }
    return cur;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
