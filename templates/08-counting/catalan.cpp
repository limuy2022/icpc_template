#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
void catalan_numbers(int n, ll mod, ll c[]) { // c has at least n+1 entries
    c[0] = 1 % mod;
    for (int k = 1; k <= n; ++k) {
        c[k] = 0;
        // 枚举根左侧的节点数，右侧剩 k-1-i 个；卷积递推不需要逆元。
        for (int i = 0; i < k; ++i)
            c[k] = (ll)((c[k] + (i128)c[i] * c[k - 1 - i]) % mod);
    }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
