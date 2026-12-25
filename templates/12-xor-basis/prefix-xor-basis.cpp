#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
struct PrefixBasis {
    u64 a[64]{};
    ll p[64]{}; // 位置 / 删除时间 / 权值
    i128 sum = 0; // 在线最大权线性基的权值和（防大权值溢出）
    void insert(u64 x, ll w) {
        sum += w;
        for (int b = 63; b >= 0; --b) {
            if (!(x >> b & 1)) continue;
            if (!a[b]) {
                a[b] = x, p[b] = w;
                return;
            }
            // 优先保留位置更右、删除更晚或权值更大的基底。
            if (w > p[b]) swap(x, a[b]), swap(w, p[b]);
            x ^= a[b];
        }
        sum -= w; // 消成 0 时丢弃的恰为环上最小权向量
    }
    u64 max_xor(ll lim, u64 x = 0) const {
        for (int b = 63; b >= 0; --b)
            if (a[b] && p[b] >= lim) x = max(x, x ^ a[b]);
        return x;
    }
    bool contains(ll lim, u64 x) const {
        for (int b = 63; b >= 0; --b)
            if (x >> b & 1) {
                if (!a[b] || p[b] < lim) return false;
                x ^= a[b];
            }
        return true;
    }
    int rank(ll lim) const {
        int r = 0;
        for (int b = 0; b < 64; ++b) r += (a[b] && p[b] >= lim);
        return r;
    }
};
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
