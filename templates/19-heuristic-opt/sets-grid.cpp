#include <bits/stdc++.h>
using namespace std;
// 1. 时间戳集合 FastSet（只增不删，O(1) 清空）与随机采样集合 IndexedSet（O(1) 增删/抽样）
struct FastSet {
    vector<int> vis;
    int stamp = 0;
    FastSet(int n = 0) : vis(n + 1) {}
    // vis 和 stamp 初始都为 0，首次插入前也要先 clear()。
    void clear() { ++stamp; }
    bool has(int x) const { return vis[x] == stamp; }
    bool insert(int x) { return vis[x] == stamp ? false : (vis[x] = stamp, true); }
};
struct IndexedSet {
    vector<int> pos, elems; // elems 紧凑存放当前元素，pos[x] 为其下标（-1 表示不在）
    IndexedSet(int n = 0) : pos(n + 1, -1) {}
    bool has(int x) const { return pos[x] != -1; }
    bool insert(int x) {
        if (pos[x] != -1) return false;
        return pos[x] = (int)elems.size(), elems.push_back(x), true;
    }
    bool erase(int x) { // Swap & Pop：用末尾覆盖后 pop_back，O(1)
        int i = pos[x];
        if (i == -1) return false;
        int last = elems.back();
        return elems[i] = last, pos[last] = i, pos[x] = -1, elems.pop_back(), true;
    }
    int sample(uint64_t r) const { return elems[r % elems.size()]; }
    void clear() {
        for (int x : elems) pos[x] = -1;
        elems.clear();
    }
};
// 2. 二维均匀网格分桶：按格宽 cell 分桶，O(1) 插入与查半径 R 内近邻点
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
        // 扫描方格只做粗筛，回调中还要按实际距离过滤。
        for (int dy = max(0, cy - r); dy <= min(H - 1, cy + r); ++dy)
            for (int dx = max(0, cx - r); dx <= min(W - 1, cx + r); ++dx)
                for (int id : buc[dy * W + dx]) f(id);
    }
};
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
