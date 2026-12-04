#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "modular-arithmetic.cpp"
#endif // PDF: endhide
ll prime_count(ll n) { // n >= 0; O(n^{3/4} / log n)
    if (n < 2) return 0;
    int s = (int)sqrtl((long double)n);
    while ((ll)(s + 1) * (s + 1) <= n) ++s;
    while ((ll)s * s > n) --s;
    vector<ll> vals, g;
    vector<int> id1(s + 1), id2(s + 1);
    auto idx = [&](ll v) { return v <= s ? id1[v] : id2[n / v]; };
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll v = n / l;
        r = n / v;
        (v <= s ? id1[v] : id2[n / v]) = (int)vals.size();
        vals.push_back(v);
        g.push_back(v - 1);
        if (r == n) break;
    }
    for (ll p = 2; p <= s; ++p) {
        ll before = g[id1[p - 1]];
        if (g[id1[p]] == before) continue;
        ll p2 = p * p;
        for (int i = 0; i < (int)vals.size() && vals[i] >= p2; ++i)
            g[i] -= g[idx(vals[i] / p)] - before;
    }
    return g[0];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
