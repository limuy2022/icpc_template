#include <bits/stdc++.h>
using namespace std;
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
    // 从高位优先选相反位，这一位的收益大于所有低位收益之和。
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
