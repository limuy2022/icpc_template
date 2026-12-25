#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "fft.cpp"
#include "ntt.cpp"
#include "mtt-poly-inv.cpp"
#include "poly-div-ln.cpp"
#include "poly-exp-sqrt-pow.cpp"
#endif // PDF: endhide
// 分治 NTT（半在线卷积）：f[0] = 1, f[i] = sum f[i-j] * g[j]
vector<int> cdq_ntt(const vector<int>& g, int n) {
    if (n <= 0) return {};
    vector<int> f(n);
    f[0] = 1;
    function<void(int, int)> solve = [&](int l, int r) {
        if (l + 1 == r) return;
        int mid = (l + r) >> 1;
        // 左半求完后，卷积只向右半贡献，避免左半内部被重复计算。
        solve(l, mid);
        vector<int> a(f.begin() + l, f.begin() + mid);
        vector<int> b(g.begin(), g.begin() + min((int)g.size(), r - l));
        auto c = convolution_ntt(a, b);
        for (int i = mid; i < r; ++i)
            if (i - l < (int)c.size()) f[i] = (f[i] + c[i - l]) % NTT_MOD;
        solve(mid, r);
    };
    solve(0, n);
    return f;
}
// 形式幂级数复合 f(g(x)) mod x^m，要求 g[0] == 0
vector<int> poly_comp(const vector<int>& f, const vector<int>& g, int m) {
    int B = max(1, (int)sqrt(m));
    vector<vector<int>> gp(B + 1);
    gp[0] = {1};
    for (int i = 1; i <= B; ++i) {
        gp[i] = convolution_ntt(gp[i - 1], g);
        if ((int)gp[i].size() > m) gp[i].resize(m);
    }
    vector<int> res(m), cur = {1};
    for (int i = 0; i < m; i += B) {
        vector<int> blk(m);
        for (int j = 0; j < B && i + j < (int)f.size() && i + j < m; ++j)
            for (int k = 0; k < (int)gp[j].size(); ++k)
                blk[k] = (int)((blk[k] + 1LL * f[i + j] * gp[j][k]) % NTT_MOD);
        auto term = convolution_ntt(blk, cur);
        for (int k = 0; k < m && k < (int)term.size(); ++k)
            res[k] = (res[k] + term[k]) % NTT_MOD;
        cur = convolution_ntt(cur, gp[B]);
        if ((int)cur.size() > m) cur.resize(m);
    }
    return res;
}
// 拉格朗日反演：[x^n] g(x)，其中 f(g(x)) = x，f[0]=0, f[1]!=0
int lagrange_inversion_nth(const vector<int>& f, int n) {
    if (n == 0) return 0;
    vector<int> h(f.begin() + 1, f.begin() + min((int)f.size(), n + 1));
    auto pw = poly_pow(poly_inv(h, n), n, n);
    return (int)(1LL * pw[n - 1] * ntt_pow(n, NTT_MOD - 2) % NTT_MOD);
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
