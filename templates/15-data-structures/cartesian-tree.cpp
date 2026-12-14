#include <bits/stdc++.h>
using namespace std;
// 笛卡尔树（O(n) 单调栈构建，满足小根堆性质，1-based）
// 返回根下标；ls[u]/rs[u] 为左右儿子，0 表示空
constexpr int CART_N = 200005;
int build_cartesian_tree(const int a[], int n, int ls[], int rs[]) {
    static int st[CART_N];
    int top = 0;
    fill_n(rs + 1, n, 0);
    for (int i = 1; i <= n; ++i) {
        int last = 0;
        // 栈保存右链，最后弹出的子树变成新点的左子树。
        while (top && a[st[top]] > a[i]) {
            last = st[top--];
        }
        if (top) rs[st[top]] = i;
        ls[i] = last;
        st[++top] = i;
    }
    return top ? st[1] : 0;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
