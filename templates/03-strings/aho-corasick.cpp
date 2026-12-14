#include <bits/stdc++.h>
using namespace std;
namespace AC {
struct ACNode {
    int go[26]{};
    int fail = 0;
};
constexpr int AC_CAP = 200005;
ACNode ac[AC_CAP];
int sz = 1, order[AC_CAP], used = 0;
void init() {
    ac[0] = {};
    sz = 1;
    used = 0;
}
int insert(string_view s) {
    int u = 0;
    for (char ch : s) {
        int c = ch - 'a';
        if (!ac[u].go[c]) {
            ac[sz] = {};
            ac[u].go[c] = sz++;
        }
        u = ac[u].go[c];
    }
    return u; // save endpoint for this pattern
}
void build() {
    used = 0;
    for (int c = 0; c < 26; ++c)
        if (ac[0].go[c]) order[used++] = ac[0].go[c];
    // 按深度递增处理，计算子节点 fail 时，父亲的 fail 已补全转移。
    for (int i = 0; i < used; ++i) {
        int u = order[i], f = ac[u].fail;
        for (int c = 0; c < 26; ++c) {
            int v = ac[u].go[c];
            if (v) {
                ac[v].fail = ac[f].go[c];
                order[used++] = v;
            } else
                ac[u].go[c] = ac[f].go[c];
        }
    }
}
long long occ[AC_CAP];
void calc(string_view text) {
    fill_n(occ, sz, 0);
    int u = 0;
    for (char ch : text) {
        u = ac[u].go[ch - 'a'];
        ++occ[u];
    }
    // 逆 BFS 让长串先向后缀贡献，重叠匹配也会计入。
    for (int i = used - 1; i >= 0; --i) {
        int v = order[i];
        occ[ac[v].fail] += occ[v];
    }
}
} // namespace AC
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
