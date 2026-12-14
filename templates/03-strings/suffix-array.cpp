#include <bits/stdc++.h>
using namespace std;
constexpr int SA_CAP = 200005;
int sa[SA_CAP], rk[SA_CAP], oldrk[SA_CAP], id[SA_CAP], cnt[SA_CAP], height[SA_CAP];
void build_sa(string_view s) {
    int n = s.size(), m = max(n, 256);
    if (!n) return;
    fill_n(cnt, m, 0);
    for (int i = 0; i < n; ++i) ++cnt[rk[i] = (unsigned char)s[i]];
    for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; --i) sa[--cnt[rk[i]]] = i;
    for (int w = 1, p = 0; w < n && p < n; w <<= 1, m = p) {
        p = 0;
        // 按第二关键字排起点：后半为空的在前，其余由旧 sa 左移 w 得到。
        for (int i = n - w; i < n; ++i) id[p++] = i;
        for (int i = 0; i < n; ++i)
            if (sa[i] >= w) id[p++] = sa[i] - w;
        fill_n(cnt, m, 0);
        for (int i = 0; i < n; ++i) ++cnt[rk[id[i]]];
        for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
        // 倒序填桶保证第一关键字相同时保留第二关键字顺序。
        for (int i = n - 1; i >= 0; --i) sa[--cnt[rk[id[i]]]] = id[i];
        copy_n(rk, n, oldrk);
        auto same = [&](int a, int b) {
            int ra = a + w < n ? oldrk[a + w] : -1;
            int rb = b + w < n ? oldrk[b + w] : -1;
            return oldrk[a] == oldrk[b] && ra == rb;
        };
        rk[sa[0]] = 0;
        p = 1;
        for (int i = 1; i < n; ++i) rk[sa[i]] = same(sa[i - 1], sa[i]) ? p - 1 : p++;
    }
    for (int i = 0; i < n; ++i) rk[sa[i]] = i;
    height[0] = 0;
    // Kasai：两后缀同时去掉首字符，公共前缀最多少一位。
    for (int i = 0, k = 0; i < n; ++i) {
        if (!rk[i]) continue;
        int j = sa[rk[i] - 1];
        if (k) --k;
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        height[rk[i]] = k;
    }
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
