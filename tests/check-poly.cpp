#include <cassert>
#include "templates/11-fft/fft.cpp"
#include "templates/11-fft/ntt.cpp"
#include "templates/11-fft/mtt-poly-inv.cpp"
#include "templates/11-fft/poly-div-ln.cpp"
#include "templates/11-fft/poly-exp-sqrt-pow.cpp"
#include "templates/11-fft/bostan-mori.cpp"
#include "templates/11-fft/poly-eval-interp.cpp"
#include "templates/11-fft/poly-shift-czt.cpp"
#include "templates/11-fft/poly-cdq-comp.cpp"

int eval_poly(const vector<int>& f, int x) {
    long long r = 0, pw = 1;
    for (int v : f) {
        r = (r + v * pw) % NTT_MOD;
        pw = pw * x % NTT_MOD;
    }
    return (int)r;
}

int main() {
    mt19937 rng(1101);
    // 1. poly_div_mod, poly_ln, poly_exp, poly_sqrt, poly_pow
    for (int t = 0; t < 20; ++t) {
        int n = 5 + rng() % 12, m = 2 + rng() % 6;
        vector<int> a(n), b(m);
        for (int& x : a) x = rng() % NTT_MOD;
        for (int& x : b) x = rng() % NTT_MOD;
        if (b.back() == 0) b.back() = 1;
        auto [q, r] = poly_div_mod(a, b);
        auto qb = convolution_ntt(q, b);
        for (int i = 0; i < max((int)a.size(), (int)qb.size()); ++i) {
            int lhs = i < (int)a.size() ? a[i] : 0;
            int rhs = ((i < (int)qb.size() ? qb[i] : 0) + (i < (int)r.size() ? r[i] : 0)) % NTT_MOD;
            assert(lhs == rhs);
        }
        int sz = 12;
        vector<int> f(sz);
        for (int& x : f) x = rng() % NTT_MOD;
        f[0] = 1;
        auto lnf = poly_ln(f, sz);
        assert(poly_exp(lnf, sz) == f);
        auto sq = poly_sqrt(f, sz);
        auto sq2 = convolution_ntt(sq, sq);
        sq2.resize(sz);
        assert(sq2 == f);
        auto p3 = poly_pow(f, 3, sz);
        auto brute = convolution_ntt(convolution_ntt(f, f), f);
        brute.resize(sz);
        assert(p3 == brute);
    }
    // 2. Bostan-Mori & linear_recurrence (Fibonacci + 20 random recurrences incl. n < d)
    {
        vector<int> fib = {0, 1}, c = {1, 1};
        assert(linear_recurrence(fib, c, 0) == 0);
        assert(linear_recurrence(fib, c, 1) == 1);
        assert(linear_recurrence(fib, c, 10) == 55);
        assert(linear_recurrence(fib, c, 20) == 6765);
        for (int tc = 0; tc < 20; ++tc) {
            int d = 1 + rng() % 8;
            vector<int> init(d), rc(d);
            for (int& x : init) x = rng() % NTT_MOD;
            for (int& x : rc) x = rng() % NTT_MOD;
            vector<int> a = init;
            int lim = d + 1 + rng() % 40;
            for (int i = d; i <= lim; ++i) {
                long long v = 0;
                for (int j = 0; j < d; ++j) v = (v + 1LL * rc[j] * a[i - 1 - j]) % NTT_MOD;
                a.push_back((int)v);
            }
            assert(linear_recurrence(init, rc, 0) == a[0]);
            assert(linear_recurrence(init, rc, d - 1) == a[d - 1]);
            assert(linear_recurrence(init, rc, lim) == a[lim]);
        }
    }
    // 3. Multipoint eval & fast interp (20 random cases with varying sizes)
    for (int tc = 0; tc < 20; ++tc) {
        int n = 1 + rng() % 18;
        vector<int> f(n);
        for (int& x : f) x = rng() % NTT_MOD;
        set<int> used;
        vector<int> xs;
        while ((int)xs.size() < n) {
            int x = rng() % 100000;
            if (used.insert(x).second) xs.push_back(x);
        }
        auto ys = poly_multipoint_eval(f, xs);
        for (int i = 0; i < n; ++i) assert(ys[i] == eval_poly(f, xs[i]));
        auto g = poly_fast_interp(xs, ys);
        g.resize(n);
        assert(g == f);
    }
    // 4. Taylor shift, value shift, Chirp Z (20 random cases)
    for (int tc = 0; tc < 20; ++tc) {
        int n = 1 + rng() % 14;
        vector<int> f(n);
        for (int& x : f) x = rng() % NTT_MOD;
        int c = rng() % 1000;
        auto g = poly_taylor_shift(f, c);
        for (int x = 0; x < 8; ++x)
            assert(eval_poly(g, x) == eval_poly(f, (x + c) % NTT_MOD));
        vector<int> y0(n);
        for (int i = 0; i < n; ++i) y0[i] = eval_poly(f, i);
        int m = 1 + rng() % 10, start = n + rng() % 50;
        auto ys = poly_value_shift(y0, m, start);
        for (int k = 0; k < m; ++k) assert(ys[k] == eval_poly(f, start + k));
        int base = 1 + rng() % 100;
        auto cz = chirp_z(f, base, m);
        long long pw = 1;
        for (int k = 0; k < m; ++k) {
            assert(cz[k] == eval_poly(f, (int)pw));
            pw = pw * base % NTT_MOD;
        }
    }
    // 5. CDQ NTT, poly_comp, Lagrange inversion (randomized vs brute)
    for (int tc = 0; tc < 15; ++tc) {
        int n = 2 + rng() % 14;
        vector<int> g(n);
        for (int i = 1; i < n; ++i) g[i] = rng() % NTT_MOD;
        auto f = cdq_ntt(g, n);
        vector<int> expect(n);
        expect[0] = 1;
        for (int i = 1; i < n; ++i)
            for (int j = 1; j <= i; ++j)
                expect[i] = (int)((expect[i] + 1LL * expect[i - j] * g[j]) % NTT_MOD);
        assert(f == expect);

        // Random poly_comp f(h(x)) mod x^n vs O(n^3) brute
        vector<int> pf(n), ph(n);
        for (int& x : pf) x = rng() % NTT_MOD;
        for (int i = 1; i < n; ++i) ph[i] = rng() % NTT_MOD;
        auto comp = poly_comp(pf, ph, n);
        vector<int> brute_c(n, 0), cur_pw(n, 0);
        cur_pw[0] = 1;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                brute_c[j] = (int)((brute_c[j] + 1LL * pf[i] * cur_pw[j]) % NTT_MOD);
            vector<int> nxt(n, 0);
            for (int a = 0; a < n; ++a)
                for (int b = 0; a + b < n; ++b)
                    nxt[a + b] = (int)((nxt[a + b] + 1LL * cur_pw[a] * ph[b]) % NTT_MOD);
            cur_pw.swap(nxt);
        }
        assert(comp == brute_c);

        // Random invertible power series: f(0)=0, f'(0)!=0 -> verify f(f^{-1}(x)) = x
        vector<int> rf(n);
        rf[1] = 1 + rng() % (NTT_MOD - 1);
        for (int i = 2; i < n; ++i) rf[i] = rng() % NTT_MOD;
        vector<int> rinv(n, 0);
        for (int k = 1; k < n; ++k) rinv[k] = lagrange_inversion_nth(rf, k);
        auto id = poly_comp(rf, rinv, n);
        assert(id[0] == 0 && id[1] == 1);
        for (int i = 2; i < n; ++i) assert(id[i] == 0);
    }
}
