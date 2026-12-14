#include <bits/stdc++.h>
using namespace std;
// 笛卡尔树（O(n) 单调栈构建，满足小根堆性质，1-based）
// 返回根下标；ls[u]/rs[u] 为左右儿子，0 表示空
int build_cartesian_tree(const vector<int>& a, vector<int>& ls, vector<int>& rs) {
    int n = (int)a.size() - 1;
    ls.assign(n + 1, 0);
    rs.assign(n + 1, 0);
    vector<int> st;
    for (int i = 1; i <= n; ++i) {
        int last = 0;
        // 栈保存右链，最后弹出的子树变成新点的左子树。
        while (!st.empty() && a[st.back()] > a[i]) {
            last = st.back();
            st.pop_back();
        }
        if (!st.empty()) rs[st.back()] = i;
        ls[i] = last;
        st.push_back(i);
    }
    return st.empty() ? 0 : st.front();
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
