#include <bits/stdc++.h>
using namespace std;
// 1. 赛场首选：mt19937 / mt19937_64 + random_device{}() 一次性播种
mt19937 rng32(random_device{}());
mt19937_64 rng64(random_device{}());

// 2. 沙箱兜底播种：若冷门 OJ 沙箱禁用了 /dev/urandom 或 getrandom，改用时钟播种
uint64_t time_seed() {
    return (uint64_t)chrono::steady_clock::now().time_since_epoch().count();
}

// 3. 均匀整数 / 实数生成（严禁写 rand() % n，存在取模偏差且 Windows RAND_MAX 仅 32767）
long long rand_int(long long l, long long r) { // 闭区间 [l, r]
    // 用均匀分布生成闭区间整数，避免直接取模造成偏差。
    return uniform_int_distribution<long long>(l, r)(rng64);
}
double rand_real(double l = 0.0, double r = 1.0) { // 半开区间 [l, r)
    return uniform_real_distribution<double>(l, r)(rng64);
}

// 4. 极速轻量伪随机（适合模拟退火/卡常热循环，比 mt19937 更小更快）
uint64_t xs_state = random_device{}() | 1ULL; // 必须非零
uint64_t xorshift64() {
    uint64_t x = xs_state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    return xs_state = x;
}
uint64_t splitmix64(uint64_t x) { // 极高质量 64 位整数混洗/防 Hack 哈希核心
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {
    vector<int> a = {1, 2, 3, 4, 5};
    shuffle(a.begin(), a.end(), rng32); // 替代已废弃的 random_shuffle
    long long v = rand_int(-10, 10);
    double d = rand_real(0.0, 1.0);
    uint64_t u = xorshift64() ^ splitmix64(time_seed());
    if (v < -10 || v > 10 || d < 0.0 || d >= 1.0 || u == 0) return 1;
}
#endif // PDF: endhide
