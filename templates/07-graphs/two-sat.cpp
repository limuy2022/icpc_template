#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#include "scc.cpp"
#endif // PDF: endhide
void add_or(int i, bool a, int j, bool b) {
    // A 或 B 等价于两条蕴含边：非 A 推出 B，非 B 推出 A。
    int x = 2 * i - 1 + a, y = 2 * j - 1 + b;
    SCC::add(2 * i - a, y);
    SCC::add(2 * j - b, x);
}
void imply(int i, bool a, int j, bool b) {
    add_or(i, !a, j, b); // (x_i=a) => (x_j=b)
}
void force(int i, bool value) {
    add_or(i, value, i, value);
}
int sat_value[GN];
bool solve_2sat(int n) {
    SCC::build();
    // 同分量即矛盾；本模板按逆拓扑编号，选编号较小的文字为真。
    for (int i = 1; i <= n; ++i) {
        if (SCC::id[2 * i] == SCC::id[2 * i - 1]) return false;
        sat_value[i] = SCC::id[2 * i] < SCC::id[2 * i - 1];
    }
    return true;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
