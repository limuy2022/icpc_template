#include <bits/stdc++.h>
using namespace std;
// 1. 高精度卡时器（基于 steady_clock，每 1024 步查一次避免频繁系统调用）
struct Timer {
    chrono::steady_clock::time_point st = chrono::steady_clock::now();
    double ms() const {
        return chrono::duration<double, milli>(chrono::steady_clock::now() - st)
            .count();
    }
};
// 2. 极速伪随机（适合 SA 热循环，比 mt19937 更轻量）
namespace SA {
uint64_t rng = random_device{}() | 1ULL;
uint64_t rnd() {
    uint64_t x = rng;
    x ^= x << 13, x ^= x >> 7, x ^= x << 17;
    return rng = x;
}
double rand01() {
    return (rnd() >> 11) * 0x1.0p-53;
} // [0, 1)

// 3. 时间驱动模拟退火模板（以最小化 TSP 路径长度为例，可按题替换状态与邻域）
pair<double, vector<int>> tsp(const vector<vector<double>>& dist, double limit_ms,
                              double T0 = 100.0, double T1 = 1e-3) {
    int n = (int)dist.size();
    vector<int> cur(n), best(n);
    iota(cur.begin(), cur.end(), 0);
    auto calc = [&](const vector<int>& p) {
        double s = 0;
        for (int i = 0; i < n; ++i) s += dist[p[i]][p[(i + 1) % n]];
        return s;
    };
    double cur_e = calc(cur), best_e = cur_e;
    best = cur;
    if (n <= 3) return {best_e, best};
    Timer tm;
    double T = T0;
    for (int iter = 0;; ++iter) {
        if ((iter & 1023) == 0) {
            double prog = tm.ms() / limit_ms;
            if (prog >= 1.0) break;
            T = T0 * pow(T1 / T0, prog); // 指数降温
        }
        // 邻域：2-opt 翻转区间 [l, r]，O(1) 算增量 delta
        int l = (int)(rnd() % n), r = (int)(rnd() % n);
        if (l == r) continue;
        if (l > r) swap(l, r);
        if (l == 0 && r == n - 1) continue;
        int pl = (l - 1 + n) % n, nr = (r + 1) % n;
        // 只算两条边的变化要求距离对称，否则段内反向的边也会改变代价。
        double delta = (dist[cur[pl]][cur[r]] + dist[cur[l]][cur[nr]]) -
                       (dist[cur[pl]][cur[l]] + dist[cur[r]][cur[nr]]);
        if (delta <= 0 || rand01() < exp(-delta / T)) {
            reverse(cur.begin() + l, cur.begin() + r + 1);
            cur_e += delta;
            if (cur_e < best_e) best_e = cur_e, best = cur;
        }
    }
    return {best_e, best};
}
} // namespace SA
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
