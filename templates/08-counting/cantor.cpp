#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#include "../15-data-structures/fenwick.cpp"
#endif // PDF: endhide

namespace Cantor {
void perm_to_lehmer(int n, const int p[], int c[]) { // 排列 -> 阶乘进制
    BIT::init(n);
    for (int i = n; i >= 1; --i) {
        c[i] = (int)BIT::sum(p[i] - 1);
        BIT::add(p[i], 1);
    }
}
void lehmer_to_perm(int n, const int c[], int p[]) { // 阶乘进制 -> 排列
    BIT::N = n;
    // O(n) 构造全 1 树状数组：节点 i 管理长度为 lowbit(i) 的区间。
    for (int i = 1; i <= n; ++i) BIT::tr[i] = i & -i;
    for (int i = 1; i <= n; ++i) {
        p[i] = BIT::kth(c[i] + 1);
        BIT::add(p[i], -1);
    }
}
ll cantor_mod(int n, const int p[], ll mod) { // 0-based 排名 mod P
    BIT::init(n);
    ll ans = 0, fac = 1 % mod;
    for (int i = n; i >= 1; --i) {
        ll c = BIT::sum(p[i] - 1);
        ans = (ans + (i128)c * fac) % mod;
        BIT::add(p[i], 1);
        fac = (i128)fac * (n - i + 1) % mod;
    }
    return ans;
}
bool inv_cantor(int n, ll k, int p[]) { // 0-based 排名 k，越界返回 false
    if (k < 0) return false;
    static int c[BIT::BIT_N];
    for (int i = n; i >= 1; --i) {
        int base = n - i + 1;
        c[i] = (int)(k % base);
        k /= base;
    }
    if (k) return false; // k >= n!
    lehmer_to_perm(n, c, p);
    return true;
}
int lehmer_add(int n, const int a[], const int b[], int out[]) { // CF501D
    int carry = 0;
    for (int i = n; i >= 1; --i) {
        int base = n - i + 1, s = a[i] + b[i] + carry;
        // 第 i 位权值为 (n-i)!，满 base = n-i+1 向高位进 1。
        out[i] = s % base;
        carry = s / base;
    }
    return carry; // 非零表示已对 n! 回绕
}
int lehmer_sub(int n, const int a[], const int b[], int out[]) {
    int borrow = 0;
    for (int i = n; i >= 1; --i) {
        int base = n - i + 1, s = a[i] - b[i] - borrow;
        borrow = s < 0;
        out[i] = s + (borrow ? base : 0);
    }
    return borrow;
}
ll lehmer_shift(int n, int c[], ll d) { // c = (c + d) mod n!，返回圈数
    for (int i = n; i >= 1 && d; --i) {
        int base = n - i + 1;
        i128 s = (i128)c[i] + d;
        // 向负无穷取整，确保余数落在 [0, base - 1]。
        ll q = (ll)(s / base - (s % base < 0));
        c[i] = (int)(s - (i128)q * base);
        d = q;
    }
    return d;
}
} // namespace Cantor

#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
