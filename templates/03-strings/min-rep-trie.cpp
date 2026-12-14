#include <bits/stdc++.h>
using namespace std;
// 最小表示法：返回循环同构中字典序最小串的起始下标（0-based），O(n)
int min_representation(string_view s) {
    int n = (int)s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b)
            ++k;
        else {
            (a > b ? i : j) += k + 1;
            if (i == j) ++j;
            k = 0;
        }
    }
    return min(i, j);
}
// 01-Trie：维护 31 位非负整数集合，O(31) 插入与查最大异或
namespace T01 {
constexpr int T01_M = 200005 * 32;
int ch[T01_M][2], tot;
void init() {
    tot = 1;
    ch[1][0] = ch[1][1] = 0;
}
void insert(int x) {
    int u = 1;
    for (int b = 30; b >= 0; --b) {
        int c = (x >> b) & 1;
        if (!ch[u][c]) {
            ch[u][c] = ++tot;
            ch[tot][0] = ch[tot][1] = 0;
        }
        u = ch[u][c];
    }
}
int max_xor(int x) { // 调用前须至少插入一个数
    int u = 1, res = 0;
    for (int b = 30; b >= 0; --b) {
        int c = (x >> b) & 1;
        if (ch[u][c ^ 1])
            res |= 1 << b, u = ch[u][c ^ 1];
        else
            u = ch[u][c];
    }
    return res;
}
} // namespace T01
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
