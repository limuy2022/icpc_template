#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
// 在线整数动态凸包：支持 O(log n) 插点、O(log n) 判包含、O(1) 维护两倍面积
namespace DynHull {
struct Half {
    map<ll, ll> m;
    i128 area2 = 0;
    static i128 trap(pair<ll, ll> a, pair<ll, ll> b) {
        return (i128(b.first) - a.first) * (i128(a.second) + b.second);
    }
    static bool bad_mid(pair<ll, ll> a, pair<ll, ll> b, pair<ll, ll> c) {
        return (i128(b.first) - a.first) * (i128(c.second) - a.second) -
                   (i128(b.second) - a.second) * (i128(c.first) - a.first) >=
               0;
    }
    void erase_it(map<ll, ll>::iterator it) {
        bool hl = it != m.begin(), hr = next(it) != m.end();
        if (hl) area2 -= trap(*prev(it), *it);
        if (hr) area2 -= trap(*it, *next(it));
        if (hl && hr) area2 += trap(*prev(it), *next(it));
        m.erase(it);
    }
    bool inside(ll x, ll y) const {
        auto it = m.lower_bound(x);
        if (it != m.end() && it->first == x) return y <= it->second;
        if (it == m.end() || it == m.begin()) return false;
        auto a = *prev(it), b = *it;
        return (i128(b.first) - a.first) * (i128(y) - a.second) -
                   (i128(b.second) - a.second) * (i128(x) - a.first) <=
               0;
    }
    void add(ll x, ll y) {
        if (inside(x, y)) return;
        auto it = m.find(x);
        if (it != m.end()) erase_it(it);
        it = m.emplace(x, y).first;
        bool hl = it != m.begin(), hr = next(it) != m.end();
        if (hl && hr) area2 -= trap(*prev(it), *next(it));
        if (hl) area2 += trap(*prev(it), *it);
        if (hr) area2 += trap(*it, *next(it));
        // 上凸壳向右拐，向左右弹掉落在新折线下方的旧顶点。
        while (it != m.begin() && prev(it) != m.begin() &&
               bad_mid(*prev(prev(it)), *prev(it), *it))
            erase_it(prev(it));
        while (next(it) != m.end() && next(next(it)) != m.end() &&
               bad_mid(*it, *next(it), *next(next(it))))
            erase_it(next(it));
    }
};
Half up, lo; // lo 存 (x, -y)，两半梯形两倍面积之和即凸包两倍面积
void init() {
    up = {}, lo = {};
}
void add(ll x, ll y) {
    up.add(x, y), lo.add(x, -y);
}
bool inside(ll x, ll y) {
    return up.inside(x, y) && lo.inside(x, -y);
}
i128 area2() {
    return up.area2 + lo.area2;
}
} // namespace DynHull
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
