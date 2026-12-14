#include <bits/stdc++.h>
using namespace std;
// Main-Lorentz 算法：O(n log n) 找出字符串中所有平方串（tandem repeats）
// 返回所有平方串 {起点 l, 半长 len}（对应 s[l..l+2*len-1]，0-based）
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
void ml_solve(const string& s, int shift, vector<pair<int, int>>& out) {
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
        // 两侧能延伸的总长至少为周期 l，才可能拼出相邻两段。
        if (k1 + k2 >= l) {
            int lo = max(1, l - k2), hi = min(l, k1);
            for (int l1 = lo; l1 <= hi; ++l1) {
                if (cntr < nu && l1 == l) continue;
                int pos = (cntr < nu) ? cntr - l1 : cntr - l - l1 + 1;
                if (pos >= 0 && pos + 2 * l <= n) out.push_back({shift + pos, l});
            }
        }
    }
}
vector<pair<int, int>> main_lorentz(const string& s) {
    vector<pair<int, int>> res;
    ml_solve(s, 0, res);
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
