#include <bits/stdc++.h>
using namespace std;
namespace SAM {
constexpr int SAM_CAP = 200005;
int ch[SAM_CAP][26], fa[SAM_CAP], len[SAM_CAP];
long long occ[SAM_CAP];
int last = 1, sz = 1;
void init() {
    memset(ch[1], 0, sizeof(ch[1]));
    fa[1] = len[1] = 0;
    occ[1] = 0;
    last = sz = 1;
}
void extend(char c0) {
    int c = c0 - 'a', cur = ++sz, p = last;
    memset(ch[cur], 0, sizeof(ch[cur]));
    len[cur] = len[p] + 1;
    fa[cur] = 0;
    occ[cur] = 1;
    for (; p && !ch[p][c]; p = fa[p]) ch[p][c] = cur;
    if (!p)
        fa[cur] = 1;
    else {
        int q = ch[p][c];
        if (len[p] + 1 == len[q])
            fa[cur] = q;
        else {
            // 长度不连续，拆出较短的一组，克隆不对应新结束位置。
            int cl = ++sz;
            memcpy(ch[cl], ch[q], sizeof(ch[q]));
            fa[cl] = fa[q];
            len[cl] = len[p] + 1;
            occ[cl] = 0;
            for (; p && ch[p][c] == q; p = fa[p]) ch[p][c] = cl;
            fa[q] = fa[cur] = cl;
        }
    }
    last = cur;
}
void propagate() { // call once after all extend
    static int buc[SAM_CAP], ord[SAM_CAP];
    int mx = 0;
    for (int i = 1; i <= sz; ++i) mx = max(mx, len[i]);
    fill_n(buc, mx + 1, 0);
    for (int i = 1; i <= sz; ++i) ++buc[len[i]];
    for (int i = 1; i <= mx; ++i) buc[i] += buc[i - 1];
    for (int i = 1; i <= sz; ++i) ord[buc[len[i]]--] = i;
    // 按长度递减汇总，每个结束位置也属于所有后缀。
    for (int i = sz; i >= 2; --i) occ[fa[ord[i]]] += occ[ord[i]];
}
} // namespace SAM
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
