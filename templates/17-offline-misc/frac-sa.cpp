#include <bits/stdc++.h>
using namespace std;
// 1) 0/1 分数规划：从 n 个物品选恰好 k 个最大化 sum(a_i) / sum(b_i)（b_i > 0）
double frac_programming_k(const vector<double>& a, const vector<double>& b, int k) {
    int n = (int)a.size();
    double l = 0, r = 1e9;
    vector<double> d(n);
    for (int it = 0; it < 60; ++it) {
        double mid = 0.5 * (l + r);
        for (int i = 0; i < n; ++i) d[i] = a[i] - mid * b[i];
        nth_element(d.begin(), d.begin() + k, d.end(), greater<double>());
        double sum = 0;
        for (int i = 0; i < k; ++i) sum += d[i];
        if (sum >= 0)
            l = mid;
        else
            r = mid;
    }
    return l;
}
// 2) 模拟退火（以求二维多点加权费马点为例：最小化 sum w_i * dist(P, P_i)）
pair<double, double> simulated_annealing_fermat(const vector<array<double, 3>>& pts) {
    double x = 0, y = 0;
    for (auto& p : pts) x += p[0], y += p[1];
    x /= (double)pts.size(), y /= (double)pts.size();
    auto energy = [&](double cx, double cy) {
        double s = 0;
        for (auto& p : pts) s += p[2] * hypot(cx - p[0], cy - p[1]);
        return s;
    };
    double cur = energy(x, y), bx = x, by = y, best = cur;
    static mt19937 rng(random_device{}());
    uniform_real_distribution<double> u01(0.0, 1.0), u11(-1.0, 1.0);
    for (int run = 0; run < 3; ++run) {
        double cx = bx, cy = by, ce = best;
        for (double T = 1000.0; T > 1e-8; T *= 0.992) {
            double nx = cx + u11(rng) * T, ny = cy + u11(rng) * T;
            double ne = energy(nx, ny), diff = ne - ce;
            if (diff < 0 || exp(-diff / T) > u01(rng)) {
                cx = nx, cy = ny, ce = ne;
                if (ce < best) best = ce, bx = cx, by = cy;
            }
        }
    }
    return {bx, by};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
