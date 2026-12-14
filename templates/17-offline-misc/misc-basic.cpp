#include <bits/stdc++.h>
using namespace std;
// 1) 悬线法：01 矩阵最大全 1 子矩形面积，O(nm)
template <int M> int maximal_rectangle(const int g[][M], int n, int m) {
    int ans = 0;
    constexpr int RECT_M = 200005;
    static int h[RECT_M], l[RECT_M], r[RECT_M];
    fill_n(h, m, 0), fill_n(l, m, 0), fill_n(r, m, m - 1);
    for (int i = 0; i < n; ++i) {
        int cl = 0, cr = m - 1;
        for (int j = 0; j < m; ++j) {
            if (g[i][j])
                ++h[j], l[j] = max(l[j], cl);
            else
                h[j] = 0, l[j] = 0, cl = j + 1;
        }
        for (int j = m - 1; j >= 0; --j) {
            if (g[i][j])
                r[j] = min(r[j], cr), ans = max(ans, h[j] * (r[j] - l[j] + 1));
            else
                r[j] = m - 1, cr = j - 1;
        }
    }
    return ans;
}
// 2) 约瑟夫问题（0-based，n 人每数到 k 淘汰）：O(k log n)
long long josephus(long long n, long long k) {
    if (k == 1) return n - 1;
    long long res = 0;
    for (long long i = 2; i <= n;) {
        if (res + k < i) {
            long long step = min(n - i + 1, (i - 2 - res) / (k - 1));
            res += step * k, i += step;
        } else {
            res = (res + k) % i, ++i;
        }
    }
    return res;
}
// 3) Boyer-Moore 多数投票算法（出现次数 > n/2 的主元素）
pair<bool, int> majority_element(const vector<int>& a) {
    int cand = 0, cnt = 0;
    for (int x : a) {
        // 不同元素成对抵消，若确有过半元素，最后候选一定是它。
        if (cnt == 0)
            cand = x, cnt = 1;
        else
            cnt += (x == cand ? 1 : -1);
    }
    int real_cnt = (int)count(a.begin(), a.end(), cand);
    return {real_cnt * 2 > (int)a.size(), cand};
}
// 4) Kahan-Neumaier 补偿求和（降低浮点累加误差）
double kahan_sum(const vector<double>& a) {
    double sum = 0.0, c = 0.0;
    for (double x : a) {
        double t = sum + x;
        // 按绝对值大小选择相减顺序，把加法舍掉的低位存入补偿项。
        if (fabs(sum) >= fabs(x))
            c += (sum - t) + x;
        else
            c += (x - t) + sum;
        sum = t;
    }
    return sum + c;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
