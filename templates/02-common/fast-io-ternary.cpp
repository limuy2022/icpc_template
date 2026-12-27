#include <bits/stdc++.h>
using namespace std;
// 1) fread 快读（仅用于 stdin 批量读整数）
struct FastIO {
    static constexpr int BUF = 1 << 20;
    char buf[BUF], *p1 = buf, *p2 = buf;
    int gc() {
        // [p1,p2) 是未读区间，耗尽才整块读入。
        if (p1 == p2) p2 = (p1 = buf) + fread(buf, 1, BUF, stdin);
        return p1 == p2 ? EOF : (unsigned char)*p1++;
    }
    template <class T> bool read(T& x) {
        int c = gc(), neg = 0;
        while (c != EOF && !isdigit(c)) neg = (c == '-'), c = gc();
        if (c == EOF) return false;
        make_unsigned_t<T> u = 0;
        for (; isdigit(c); c = gc()) u = u * 10 + (unsigned)(c - '0');
        return x = neg ? (T)(0 - u) : (T)u, true;
    }
};
// 快读备选 FastIn（不与 cin/scanf 混用）
struct FastIn {
    static constexpr int BUF = 1 << 20;
    char buf[BUF], *p = buf, *q = buf;
    int gc() {
        if (p == q) q = (p = buf) + fread(buf, 1, BUF, stdin);
        return p == q ? EOF : (unsigned char)*p++;
    }
    template <class T> bool read(T& x) {
        int c = gc(), neg = 0;
        while (c != EOF && (c < '0' || c > '9')) neg = (c == '-'), c = gc();
        if (c == EOF) return false;
        make_unsigned_t<T> u = 0;
        for (; c >= '0' && c <= '9'; c = gc()) u = u * 10 + (unsigned)(c - '0');
        return x = neg ? (T)(0 - u) : (T)u, true;
    }
};
// 2) 实数三分法（求单峰函数 f 在 [l, r] 上的最大值点）
template <class F> double ternary_max(double l, double r, F f, int iter = 80) {
    for (int i = 0; i < iter; ++i) {
        double m1 = l + (r - l) / 3.0, m2 = r - (r - l) / 3.0;
        if (f(m1) < f(m2))
            l = m1;
        else
            r = m2;
    }
    return 0.5 * (l + r);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
