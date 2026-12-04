#include <bits/stdc++.h>
using namespace std;
// Dancing Links X（精确覆盖：选若干行使每列恰有一个 1，1-based）
constexpr int DLX_M = 5005, DLX_N = 100005;
int dlx_L[DLX_N], dlx_R[DLX_N], dlx_U[DLX_N], dlx_D[DLX_N];
int dlx_row[DLX_N], dlx_col[DLX_N], dlx_sz[DLX_M], dlx_hd[DLX_M], dlx_tot;
vector<int> dlx_ans;
void dlx_init(int cols) {
    for (int i = 0; i <= cols; ++i)
        dlx_L[i] = i - 1, dlx_R[i] = i + 1, dlx_U[i] = dlx_D[i] = i, dlx_sz[i] = 0;
    dlx_L[0] = cols, dlx_R[cols] = 0, dlx_tot = cols;
    dlx_ans.clear();
}
void dlx_add_row(int r, const vector<int>& cols) {
    int first = dlx_tot + 1;
    for (int c : cols) {
        int u = ++dlx_tot;
        dlx_row[u] = r, dlx_col[u] = c, ++dlx_sz[c];
        dlx_U[u] = dlx_U[c], dlx_D[u] = c, dlx_D[dlx_U[c]] = u, dlx_U[c] = u;
        if (u == first)
            dlx_L[u] = dlx_R[u] = u;
        else {
            dlx_L[u] = dlx_L[first], dlx_R[u] = first;
            dlx_R[dlx_L[first]] = u, dlx_L[first] = u;
        }
    }
}
void dlx_remove(int c) {
    dlx_L[dlx_R[c]] = dlx_L[c], dlx_R[dlx_L[c]] = dlx_R[c];
    for (int i = dlx_D[c]; i != c; i = dlx_D[i])
        for (int j = dlx_R[i]; j != i; j = dlx_R[j])
            dlx_U[dlx_D[j]] = dlx_U[j], dlx_D[dlx_U[j]] = dlx_D[j],
            --dlx_sz[dlx_col[j]];
}
void dlx_restore(int c) {
    for (int i = dlx_U[c]; i != c; i = dlx_U[i])
        for (int j = dlx_L[i]; j != i; j = dlx_L[j])
            dlx_U[dlx_D[j]] = dlx_D[dlx_U[j]] = j, ++dlx_sz[dlx_col[j]];
    dlx_L[dlx_R[c]] = dlx_R[dlx_L[c]] = c;
}
bool dlx_dance() {
    if (!dlx_R[0]) return true;
    int c = dlx_R[0];
    for (int i = dlx_R[0]; i; i = dlx_R[i])
        if (dlx_sz[i] < dlx_sz[c]) c = i;
    dlx_remove(c);
    for (int i = dlx_D[c]; i != c; i = dlx_D[i]) {
        dlx_ans.push_back(dlx_row[i]);
        for (int j = dlx_R[i]; j != i; j = dlx_R[j]) dlx_remove(dlx_col[j]);
        if (dlx_dance()) return true;
        for (int j = dlx_L[i]; j != i; j = dlx_L[j]) dlx_restore(dlx_col[j]);
        dlx_ans.pop_back();
    }
    return dlx_restore(c), false;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
