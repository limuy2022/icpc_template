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
// 3) 单调队列：长度 k 滑动窗口最小值（0-based）
vector<int> sliding_window_min(const vector<int>& a, int k) {
    if (k <= 0 || k > (int)a.size()) return {};
    deque<int> dq;
    vector<int> res;
    for (int i = 0; i < (int)a.size(); ++i) {
        // 新值更小且过期更晚，被弹出的下标不再可能成为最小值。
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}
// 4) 单调栈：直方图最大矩形面积（0-based）
long long largest_histogram(vector<int> h) {
    h.push_back(0);
    vector<int> st;
    long long ans = 0;
    for (int i = 0; i < (int)h.size(); ++i) {
        while (!st.empty() && h[st.back()] > h[i]) {
            long long ht = h[st.back()];
            st.pop_back();
            // 弹栈后可用区间为 (l,i)，两端均不计入宽度。
            int l = st.empty() ? -1 : st.back();
            ans = max(ans, ht * (i - l - 1));
        }
        st.push_back(i);
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
