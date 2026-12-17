#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../05-number-theory/modular-arithmetic.cpp"
#endif // PDF: endhide
struct ReconBasis {
    u64 a[64]{}, mask[64]{};
    int id[64]{}, cnt = 0; // id[k] 为第 k 个入基向量的原始编号
    bool insert(u64 x, int idx) {
        if (cnt == 64) return false; // 满秩，避免 1ULL << 64 越界
        u64 m = 1ULL << cnt;
        for (int b = 63; b >= 0; --b) {
            if (!(x >> b & 1)) continue;
            if (!a[b]) return a[b] = x, mask[b] = m, id[cnt++] = idx, true;
            x ^= a[b], m ^= mask[b];
        }
        return false;
    }
    // 若 x 可被表示，返回 true 并将所选原始编号写入 out
    bool recon(u64 x, vector<int>& out) const {
        out.clear();
        u64 m = 0;
        for (int b = 63; b >= 0; --b)
            if (x >> b & 1) {
                if (!a[b]) return false;
                x ^= a[b], m ^= mask[b];
            }
        for (int k = 0; k < cnt; ++k)
            if (m >> k & 1) out.push_back(id[k]);
        return true;
    }
};
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
