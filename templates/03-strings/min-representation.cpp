#include <bits/stdc++.h>
using namespace std;
// 最小表示法：返回循环同构中字典序最小串的起始下标（0-based），O(n)
int min_representation(string_view s) {
    int n = (int)s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        unsigned char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b)
            ++k;
        else {
            // 较差起点及其后 k 个位置都能被对应平移后的另一串击败。
            (a > b ? i : j) += k + 1;
            if (i == j) ++j;
            k = 0;
        }
    }
    return min(i, j);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
