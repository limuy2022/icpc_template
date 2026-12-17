#include <bits/stdc++.h>
using namespace std;
constexpr int BIT_B = 1024; // 按题调整为向量位宽上限
struct BitBasis {
    using BS = bitset<BIT_B>;
    BS a[BIT_B]; // a[b][b] == 1 表示最高位 b 存在主元
    int rank = 0;
    void clear() {
        for (auto& v : a) v.reset();
        rank = 0;
    }
    bool insert(BS x) {
        for (int b = BIT_B - 1; b >= 0; --b) {
            if (!x[b]) continue;
            if (!a[b][b]) return a[b] = x, ++rank, true;
            x ^= a[b];
        }
        return false;
    }
    bool contains(BS x) const {
        for (int b = BIT_B - 1; b >= 0; --b)
            if (x[b]) {
                if (!a[b][b]) return false;
                x ^= a[b];
            }
        return true;
    }
    BS max_xor(BS x = BS()) const {
        // 仅高位受前面影响，第 b 位为 0 时异或 a[b] 必使整体变大。
        for (int b = BIT_B - 1; b >= 0; --b)
            if (a[b][b] && !x[b]) x ^= a[b];
        return x;
    }
    BS min_xor(BS x = BS()) const {
        for (int b = BIT_B - 1; b >= 0; --b)
            if (a[b][b] && x[b]) x ^= a[b];
        return x;
    }
};
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
