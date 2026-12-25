#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
struct XorBasis {
    u64 a[64]{}, d[64]{};
    int rank = 0, cnt = 0;
    bool zero = false; // 是否能由非空子集异或出 0
    bool insert(u64 x) {
        for (int b = 63; b >= 0; --b) {
            if (!(x >> b & 1)) continue;
            if (!a[b]) return a[b] = x, ++rank, true;
            x ^= a[b];
        }
        return zero = true, false;
    }
    bool contains(u64 x) const {
        for (int b = 63; b >= 0; --b)
            if (x >> b & 1) {
                if (!a[b]) return false;
                x ^= a[b];
            }
        return true;
    }
    u64 max_xor(u64 x = 0) const {
        for (int b = 63; b >= 0; --b) x = max(x, x ^ a[b]);
        return x;
    }
    u64 min_xor(u64 x = 0) const {
        for (int b = 63; b >= 0; --b) x = min(x, x ^ a[b]);
        return x;
    }
    void merge(const XorBasis& o) {
        zero |= o.zero;
        for (int b = 0; b < 64; ++b)
            if (o.a[b]) insert(o.a[b]);
    }
    void build() { // 查询 kth 前调用一次，O(64^2)
        u64 t[64];
        copy_n(a, 64, t);
        cnt = 0;
        // 从低到高消掉其他主元位，才能让系数的二进制顺序对应值的大小。
        for (int i = 0; i < 64; ++i) {
            if (!t[i]) continue;
            for (int j = 0; j < i; ++j)
                if (t[i] >> j & 1) t[i] ^= t[j];
            d[cnt++] = t[i];
        }
    }
    // 0-based 第 k 小；nonempty=true 仅考虑非空子集；越界返回 false
    bool kth(u128 k, u64& res, bool nonempty = false) const {
        // 只有线性无关时零只能由空集得到，限制非空就要跳过它。
        if (k >= ((u128)1 << cnt) - (nonempty && !zero)) return false;
        if (nonempty && !zero) ++k;
        res = 0;
        for (int i = 0; i < cnt; ++i)
            if ((k >> i) & 1) res ^= d[i];
        return true;
    }
    // 原 n 个元素所有子集（允许重复）中 0-based 第 k 大；越界返回 false
    bool kth_max_all(int n, u128 k, u64& res, bool nonempty = false) const {
        if (n < 128 && k >= ((u128)1 << n) - nonempty) return false;
        if (n == 128 && nonempty && k == ~(u128)0) return false;
        // 每个可达值均出现 2^(n-cnt) 次；仅非空只少最小的 0，不影响从大到小排名。
        u128 t = n - cnt >= 128 ? 0 : (k >> (n - cnt));
        return kth((((u128)1 << cnt) - 1) - t, res, false);
    }
};
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
