#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
namespace pb = __gnu_pbds;
struct SplitMix {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        // 整个进程共用一个盐，否则同一键再次查询会落到别的桶。
        static const uint64_t FIXED = random_device{}();
        return splitmix64(x + FIXED);
    }
};
template <class K, class V> using HashMap = pb::gp_hash_table<K, V, SplitMix>;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {
    HashMap<long long, int> mp;
    mp[42] += 3;
    auto it = mp.find(42);
    if (it != mp.end()) mp.erase(42);
}
#endif // PDF: endhide
