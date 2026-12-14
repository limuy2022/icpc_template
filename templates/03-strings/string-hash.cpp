#include <bits/stdc++.h>
using namespace std;
// 双模防 Hack 字符串哈希，O(1) 取任意子串 [l, r) 哈希（0-based）
struct DoubleHash {
    static constexpr uint64_t M1 = 1000000007ULL, M2 = 1000000009ULL;
    static uint64_t B1, B2;
    vector<uint64_t> h1, h2, p1, p2;
    DoubleHash(string_view s = "") { build(s); }
    void build(string_view s) {
        // 不同字符串须共用底数，否则子串哈希无法直接比较。
        if (!B1) {
            mt19937_64 rng(random_device{}());
            B1 = 131 + rng() % 100000000;
            B2 = 13331 + rng() % 100000000;
        }
        int n = (int)s.size();
        h1.assign(n + 1, 0), h2.assign(n + 1, 0);
        p1.assign(n + 1, 1), p2.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            uint64_t c = (unsigned char)s[i] + 1;
            h1[i + 1] = (h1[i] * B1 + c) % M1;
            h2[i + 1] = (h2[i] * B2 + c) % M2;
            p1[i + 1] = p1[i] * B1 % M1;
            p2[i + 1] = p2[i] * B2 % M2;
        }
    }
    pair<uint64_t, uint64_t> get(int l, int r) const { // [l, r)
        // 左前缀乘相应次幂对齐后相减，比较时还需确认长度相等。
        uint64_t a = (h1[r] + M1 - h1[l] * p1[r - l] % M1) % M1;
        uint64_t b = (h2[r] + M2 - h2[l] * p2[r - l] % M2) % M2;
        return {a, b};
    }
};
uint64_t DoubleHash::B1 = 0, DoubleHash::B2 = 0;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
