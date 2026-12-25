#include <bits/stdc++.h>
using namespace std;
namespace DLX {
// Dancing Links X（精确覆盖：选若干行使每列恰有一个 1，1-based）
constexpr int DLX_M = 5005, DLX_N = 100005;
int L[DLX_N], R[DLX_N], U[DLX_N], D[DLX_N];
int row[DLX_N], col[DLX_N], sz[DLX_M], tot;
vector<int> ans;
void init(int cols) {
    for (int i = 0; i <= cols; ++i)
        L[i] = i - 1, R[i] = i + 1, U[i] = D[i] = i, sz[i] = 0;
    L[0] = cols, R[cols] = 0, tot = cols;
    ans.clear();
}
void add_row(int r, vector<int> cols) {
    // 同一行内去重列号，避免重复节点在 remove/restore 时破坏十字链表。
    sort(cols.begin(), cols.end());
    cols.erase(unique(cols.begin(), cols.end()), cols.end());
    int first = tot + 1;
    for (int c : cols) {
        int u = ++tot;
        row[u] = r, col[u] = c, ++sz[c];
        U[u] = U[c], D[u] = c, D[U[c]] = u, U[c] = u;
        if (u == first)
            L[u] = R[u] = u;
        else {
            L[u] = L[first], R[u] = first;
            R[L[first]] = u, L[first] = u;
        }
    }
}
void remove(int c) {
    L[R[c]] = L[c], R[L[c]] = R[c];
    for (int i = D[c]; i != c; i = D[i])
        for (int j = R[i]; j != i; j = R[j])
            U[D[j]] = U[j], D[U[j]] = D[j], --sz[col[j]];
}
void restore(int c) {
    // 恢复顺序与删除相反，先接回最后摘掉的节点，原指针才有效。
    for (int i = U[c]; i != c; i = U[i])
        for (int j = L[i]; j != i; j = L[j]) U[D[j]] = D[U[j]] = j, ++sz[col[j]];
    L[R[c]] = R[L[c]] = c;
}
bool dance() {
    if (!R[0]) return true;
    int c = R[0];
    // 优先覆盖候选行最少的列；若该列为空，这条分支必定无解。
    for (int i = R[0]; i; i = R[i])
        if (sz[i] < sz[c]) c = i;
    remove(c);
    for (int i = D[c]; i != c; i = D[i]) {
        ans.push_back(row[i]);
        for (int j = R[i]; j != i; j = R[j]) remove(col[j]);
        if (dance()) return true;
        for (int j = L[i]; j != i; j = L[j]) restore(col[j]);
        ans.pop_back();
    }
    return restore(c), false;
}
} // namespace DLX
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
