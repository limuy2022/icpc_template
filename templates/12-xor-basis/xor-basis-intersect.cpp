#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "xor-basis.cpp"
#endif // PDF: endhide
// 返回两线性空间交集 span(A) ∩ span(B) 的一组基，O(64^2)
XorBasis intersect(const XorBasis& A, const XorBasis& B) {
    XorBasis res;
    u64 c[64], d[64]{}; // 维护不变量：d[b] ∈ span(A)，c[b]^d[b] ∈ span(B)
    copy_n(A.a, 64, c);
    copy_n(A.a, 64, d);
    for (int i = 0; i < 64; ++i) {
        u64 x = B.a[i], in_a = 0;
        if (!x) continue;
        for (int b = 63; b >= 0; --b) {
            if (!(x >> b & 1)) continue;
            if (!c[b]) {
                c[b] = x, d[b] = in_a;
                break;
            }
            x ^= c[b], in_a ^= d[b];
        }
        // 消为 0 时 in_a 同时属于 span(A) 与 span(B)。
        if (!x) res.insert(in_a);
    }
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
