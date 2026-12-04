#include <bits/stdc++.h>
using namespace std;
// 1. fread 极速读入整数（不与 cin/scanf 混用，省下几百毫秒给启发式搜索）
struct FastIn {
    static constexpr int BUF = 1 << 20;
    char buf[BUF], *p = buf, *q = buf;
    char gc() {
        if (p == q) {
            p = buf, q = buf + fread(buf, 1, BUF, stdin);
            if (p == q) return EOF;
        }
        return *p++;
    }
    template <class T> bool read(T& x) {
        char c = gc();
        while (c != EOF && c != '-' && (c < '0' || c > '9')) c = gc();
        if (c == EOF) return false;
        T sgn = 1;
        if (c == '-') sgn = -1, c = gc();
        x = 0;
        for (; c >= '0' && c <= '9'; c = gc()) x = x * 10 + (c - '0');
        x *= sgn;
        return true;
    }
};
// 2. 时间戳集合：O(1) 清空、插入、判重，替代内层循环中的 unordered_set
struct FastSet {
    vector<int> vis;
    int stamp = 0;
    FastSet(int n = 0) : vis(n + 1) {}
    void clear() { ++stamp; }
    bool has(int x) const { return vis[x] == stamp; }
    bool insert(int x) { return vis[x] == stamp ? false : (vis[x] = stamp, true); }
};
// 3. 二维均匀网格分桶：按固定格宽 cell 分桶，O(1) 插入与查半径 R 内近邻点
struct Grid2D {
    double cell;
    int W, H;
    vector<vector<int>> buc;
    Grid2D(int w, int h, double c) : cell(c), W(w), H(h), buc(w * h) {}
    int gx(double x) const { return clamp((int)(x / cell), 0, W - 1); }
    int gy(double y) const { return clamp((int)(y / cell), 0, H - 1); }
    void add(int id, double x, double y) { buc[gy(y) * W + gx(x)].push_back(id); }
    template <class F> void near(double x, double y, double R, F&& f) const {
        int r = (int)ceil(R / cell), cx = gx(x), cy = gy(y);
        for (int dy = max(0, cy - r); dy <= min(H - 1, cy + r); ++dy)
            for (int dx = max(0, cx - r); dx <= min(W - 1, cx + r); ++dx)
                for (int id : buc[dy * W + dx]) f(id);
    }
};
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
