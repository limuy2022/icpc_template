#include <bits/stdc++.h>
using namespace std;
constexpr int XOR_N = 1005; // 未知数个数上限
// 异或高斯消元：返回秩 rank，无解返回 -1；ans 存一组特解
int xor_gauss(bitset<XOR_N + 1> a[], int m, int n, bitset<XOR_N>& ans) {
    int row = 0;
    static int where[XOR_N];
    fill_n(where, n, -1);
    for (int col = 0; col < n && row < m; ++col) {
        int piv = row;
        while (piv < m && !a[piv][col]) ++piv;
        if (piv == m) continue;
        swap(a[row], a[piv]);
        // 模 2 下加减都等于异或，一次消掉整行，连同增广列一起更新。
        for (int i = 0; i < m; ++i)
            if (i != row && a[i][col]) a[i] ^= a[row];
        where[col] = row++;
    }
    for (int i = row; i < m; ++i)
        if (a[i][n]) return -1;
    ans.reset();
    for (int col = 0; col < n; ++col)
        if (where[col] != -1) ans[col] = a[where[col]][n];
    return row;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
