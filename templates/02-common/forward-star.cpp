#include <bits/stdc++.h>
using namespace std;
constexpr int GN = 2005, GA = 10010; // vertices, arc slots
template <class W = int, int N = GN, int M = GA> struct ForwardStar {
    struct Edge {
        int v, next;
        W val;
    } line[M]{};
    int n = 0, cnt = 0, head[N]{};
    ForwardStar() = default;
    ForwardStar(int n) : n(n) {}
    void init(int vertices) {
        n = vertices;
        cnt = 0;
        fill_n(head + 1, n, 0);
    }
    int add(int u, int v, W w = W{}) {
        ++cnt;
        // 头插法：新弧指向原首弧，0 表示链尾。
        line[cnt] = {v, head[u], w};
        head[u] = cnt;
        return cnt;
    }
    int add_undirected(int u, int v, W w = W{}) {
        // 每条无向边占两个弧位，容量 M 还要留出下标 0。
        int id = add(u, v, w);
        add(v, u, w);
        return id;
    }
};
using Graph = ForwardStar<>;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
