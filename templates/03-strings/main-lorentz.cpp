#include <bits/stdc++.h>
using namespace std;
// Main-Lorentz 算法：O(n log n) 找出字符串中所有平方串（tandem repeats）
// 返回互不重叠的起点区间 {l_min, l_max, len}（s[p..p+2*len-1] 均合法）
vector<int> ml_zfunc(const string& s) {
    int n = (int)s.size();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
    return z;
}
void ml_solve(const string& s, int shift, vector<array<int, 3>>& out) {
    int n = (int)s.size();
    if (n <= 1) return;
    int nu = n / 2, nv = n - nu;
    string u = s.substr(0, nu), v = s.substr(nu);
    string ru(u.rbegin(), u.rend()), rv(v.rbegin(), v.rend());
    ml_solve(u, shift, out), ml_solve(v, shift + nu, out);
    // 反串的 Z 值给出向左匹配长度，分隔符 # 不能出现在输入中。
    auto z1 = ml_zfunc(ru), z2 = ml_zfunc(v + "#" + u);
    auto z3 = ml_zfunc(ru + "#" + rv), z4 = ml_zfunc(v);
    auto get = [](const vector<int>& z, int i) {
        return (0 <= i && i < (int)z.size()) ? z[i] : 0;
    };
    for (int cntr = 0; cntr < n; ++cntr) {
        int l, k1, k2;
        if (cntr < nu) {
            l = nu - cntr;
            k1 = get(z1, nu - cntr);
            k2 = get(z2, nv + 1 + cntr);
        } else {
            l = cntr - nu + 1;
            k1 = get(z3, nu + 1 + nv - 1 - (cntr - nu));
            k2 = get(z4, (cntr - nu) + 1);
        }
        // 两侧总延伸至少为 l 时，合法起点自然构成一段连续区间且无重复。
        if (k1 + k2 >= l) {
            int lo = max(1, l - k2), hi = min(cntr < nu ? l - 1 : l, k1);
            if (lo > hi) continue;
            int ql = (cntr < nu) ? cntr - hi : cntr - l - hi + 1;
            int qr = (cntr < nu) ? cntr - lo : cntr - l - lo + 1;
            ql = max(ql, 0), qr = min(qr, n - 2 * l);
            if (ql <= qr) out.push_back({shift + ql, shift + qr, l});
        }
    }
}
vector<array<int, 3>> main_lorentz(const string& s) {
    vector<array<int, 3>> res;
    ml_solve(s, 0, res);
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
