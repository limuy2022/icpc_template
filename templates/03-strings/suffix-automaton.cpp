#include <bits/stdc++.h>
using namespace std;
constexpr int SAM_CAP = 200005;
int sam_ch[SAM_CAP][26], sam_fa[SAM_CAP], sam_len[SAM_CAP];
long long sam_occ[SAM_CAP];
int sam_last = 1, sam_sz = 1;
void sam_init() {
    memset(sam_ch[1], 0, sizeof(sam_ch[1]));
    sam_fa[1] = sam_len[1] = 0;
    sam_occ[1] = 0;
    sam_last = sam_sz = 1;
}
void sam_extend(char ch) {
    int c = ch - 'a', cur = ++sam_sz, p = sam_last;
    memset(sam_ch[cur], 0, sizeof(sam_ch[cur]));
    sam_len[cur] = sam_len[p] + 1;
    sam_fa[cur] = 0;
    sam_occ[cur] = 1;
    for (; p && !sam_ch[p][c]; p = sam_fa[p]) sam_ch[p][c] = cur;
    if (!p)
        sam_fa[cur] = 1;
    else {
        int q = sam_ch[p][c];
        if (sam_len[p] + 1 == sam_len[q])
            sam_fa[cur] = q;
        else {
            int cl = ++sam_sz;
            memcpy(sam_ch[cl], sam_ch[q], sizeof(sam_ch[q]));
            sam_fa[cl] = sam_fa[q];
            sam_len[cl] = sam_len[p] + 1;
            sam_occ[cl] = 0;
            for (; p && sam_ch[p][c] == q; p = sam_fa[p]) sam_ch[p][c] = cl;
            sam_fa[q] = sam_fa[cur] = cl;
        }
    }
    sam_last = cur;
}
void sam_propagate() { // call once after all sam_extend
    static int buc[SAM_CAP], ord[SAM_CAP];
    int mx = 0;
    for (int i = 1; i <= sam_sz; ++i) mx = max(mx, sam_len[i]);
    fill_n(buc, mx + 1, 0);
    for (int i = 1; i <= sam_sz; ++i) ++buc[sam_len[i]];
    for (int i = 1; i <= mx; ++i) buc[i] += buc[i - 1];
    for (int i = 1; i <= sam_sz; ++i) ord[buc[sam_len[i]]--] = i;
    for (int i = sam_sz; i >= 2; --i) sam_occ[sam_fa[ord[i]]] += sam_occ[ord[i]];
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
