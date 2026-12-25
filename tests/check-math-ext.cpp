#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/05-number-theory/miller-rabin.cpp"
#include "templates/05-number-theory/pollard-rho.cpp"
#include "templates/05-number-theory/multiplicative-order.cpp"
#include "templates/05-number-theory/bsgs.cpp"
#include "templates/05-number-theory/min25-sieve.cpp"
using M25::min25_solve;
#include "templates/05-number-theory/pn-sieve.cpp"
#include "templates/05-number-theory/kth-residue.cpp"
#include "templates/05-number-theory/garner.cpp"
#include "templates/05-number-theory/universal-euclid.cpp"
#include "templates/08-counting/stirling-bell-part.cpp"
#include "templates/10-gaussian-elimination/det-charpoly.cpp"
#include "templates/16-math-misc/matroid-inter.cpp"
#include "templates/16-math-misc/bigint.cpp"
#include "templates/16-math-misc/schreier-rsk.cpp"

int main() {
    mt19937 rng(1602);

    // 1. Min_25 & PN sieve vs brute across multiple n (incl. n = 1, 2, 3, 50, 300)
    {
        auto brute_m25 = [&](int n) {
            long long s = 0;
            for (int i = 1; i <= n; ++i) {
                int x = i;
                long long fv = 1;
                for (int p = 2; p * p <= x; ++p)
                    if (x % p == 0) {
                        long long pe = 1;
                        while (x % p == 0) x /= p, pe *= p;
                        fv = fv * (pe % M25::M25_MOD) % M25::M25_MOD * ((pe - 1) % M25::M25_MOD) % M25::M25_MOD;
                    }
                if (x > 1) fv = fv * x % M25::M25_MOD * (x - 1) % M25::M25_MOD;
                s = (s + fv) % M25::M25_MOD;
            }
            return s;
        };
        for (int n : {1, 2, 3, 10, 50, 300}) assert(min25_solve(n) == brute_m25(n));

        auto f_pe = [](long long p, int e) {
            long long r = 1;
            for (int i = 0; i < e; ++i) r *= p;
            return r + (e >= 2 ? e : 0);
        };
        auto g_pe = [](long long p, int e) {
            long long r = 1;
            for (int i = 0; i < e; ++i) r *= p;
            return r;
        };
        auto sum_g = [](long long n) { return n * (n + 1) / 2 % M25::M25_MOD; };
        for (int n : {1, 2, 12, 120}) {
            long long exp = 0;
            for (int i = 1; i <= n; ++i) {
                int x = i;
                long long fv = 1;
                for (int p = 2; p * p <= x; ++p)
                    if (x % p == 0) {
                        int e = 0;
                        while (x % p == 0) x /= p, ++e;
                        fv = fv * f_pe(p, e) % M25::M25_MOD;
                    }
                if (x > 1) fv = fv * f_pe(x, 1) % M25::M25_MOD;
                exp = (exp + fv) % M25::M25_MOD;
            }
            assert(pn_sieve(n, M25::M25_MOD, f_pe, g_pe, sum_g) == exp);
        }
    }

    // 2. Kth residue & Garner vs brute
    {
        int primes[] = {7, 13, 29, 97, 101};
        for (int p : primes) {
            for (int tc = 0; tc < 15; ++tc) {
                int k = 1 + rng() % 10, a = rng() % p;
                ll got = kth_residue(k, a, p);
                bool has = false;
                for (int x = 0; x < p; ++x)
                    if (pow_mod(x, k, p) == a) has = true;
                assert((got != -1) == has);
                if (got != -1) assert(pow_mod(got, k, p) == a);
            }
        }
        vector<ll> ms = {3, 5, 7, 11, 13};
        for (int tc = 0; tc < 40; ++tc) {
            ll X = rng() % (3 * 5 * 7 * 11 * 13);
            vector<ll> r(ms.size());
            for (int i = 0; i < (int)ms.size(); ++i) r[i] = X % ms[i];
            ll M = 1000000007;
            assert(garner_mod(r, ms, M) == X % M);
            assert(garner_mod(r, ms, 97) == X % 97);
        }
    }

    // 3. Universal Euclid: 100 random cases + edge cases (n=0, p=0, r=0, p>=q, r>=q)
    {
        auto z = ue_floor_sums(0, 5, 3, 2);
        assert(z.sy == 0 && z.sxy == 0 && z.sy2 == 0);
        for (int tc = 0; tc < 100; ++tc) {
            long long n = rng() % 60, p = rng() % 40, q = 1 + rng() % 20, r = rng() % 40;
            auto nd = ue_floor_sums(n, p, q, r);
            long long sy = 0, sxy = 0, sy2 = 0;
            for (long long i = 1; i <= n; ++i) {
                long long y = (p * i + r) / q;
                sy = (sy + y) % UE_MOD;
                sxy = (sxy + i * y) % UE_MOD;
                sy2 = (sy2 + y * y) % UE_MOD;
            }
            assert(nd.sy == sy && nd.sxy == sxy && nd.sy2 == sy2);
        }
    }

    // 4. Stirling, Bell, Bernoulli (Faulhaber check), Partition (knapsack DP check)
    {
        ll P = 998244353;
        static ll s1[STIR_N][STIR_N], s2[STIR_N][STIR_N];
        stirling(8, P, 1, s1);
        stirling(8, P, 2, s2);
        assert(s1[4][2] == 11 && s2[4][2] == 7 && bell_numbers(6, P)[6] == 203);
        auto B = bernoulli_numbers(8, P);
        vector<vector<ll>> C(12, vector<ll>(12));
        for (int i = 0; i < 12; ++i) {
            C[i][0] = 1;
            for (int j = 1; j <= i; ++j) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % P;
        }
        for (int m = 1; m <= 7; ++m)
            for (int n = 1; n <= 12; ++n) {
                ll brute = 0;
                for (int i = 0; i < n; ++i) brute = (brute + pow_mod(i, m, P)) % P;
                ll form = 0;
                for (int k = 0; k <= m; ++k)
                    form = (form + mul_mod(mul_mod(C[m + 1][k], B[k], P), pow_mod(n, m + 1 - k, P), P)) % P;
                form = mul_mod(form, pow_mod(m + 1, P - 2, P), P);
                assert(form == brute);
            }
        auto pt = partition_numbers(50, P);
        vector<ll> dp(51);
        dp[0] = 1;
        for (int v = 1; v <= 50; ++v)
            for (int i = v; i <= 50; ++i) dp[i] = (dp[i] + dp[i - v]) % P;
        assert(equal(dp.begin(), dp.end(), pt));
        assert(bernoulli_numbers(3, P)[1] == (P - 1) / 2 && bell_numbers(3, P)[3] == 5);
    }

    // 5. Det any mod (vs Leibniz brute) & Char poly (vs det(xI - A) at random x)
    {
        ll P = 998244353;
        for (int tc = 0; tc < 60; ++tc) {
            int n = 1 + rng() % 5;
            static ll A[CP_N][CP_N], M[CP_N][CP_N];
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) A[i][j] = int(rng() % 11) - 5;
            // Brute Leibniz determinant
            vector<int> perm(n);
            iota(perm.begin(), perm.end(), 0);
            ll exact = 0;
            do {
                int inv = 0;
                for (int i = 0; i < n; ++i)
                    for (int j = i + 1; j < n; ++j) inv += (perm[i] > perm[j]);
                ll prod = (inv & 1) ? -1 : 1;
                for (int i = 0; i < n; ++i) prod *= A[i][perm[i]];
                exact += prod;
            } while (next_permutation(perm.begin(), perm.end()));
            auto reset = [&]() {
                for (int i = 0; i < n; i++) copy_n(A[i], n, M[i]);
            };
            for (ll mod : {12LL, 100LL, 998244353LL}) {
                reset();
                assert(det_any_mod(M, n, mod) == (exact % mod + mod) % mod);
            }
            // Char poly verified at 5 random points x against det(xI - A) mod P
            reset();
            auto cp = char_poly(M, n, P);
            for (int q = 0; q < 5; ++q) {
                ll x = rng() % 50;
                ll eval = 0, pw = 1;
                for (int j = 0; j <= n; j++)
                    eval = (eval + mul_mod(cp[j], pw, P)) % P, pw = mul_mod(pw, x, P);
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) M[i][j] = (i == j ? x - A[i][j] : -A[i][j]);
                assert(eval == det_any_mod(M, n, P));
            }
        }
    }

    // 6. Matroid intersection (rainbow forest) vs 2^m brute force (60 random colored graphs)
    for (int tc = 0; tc < 60; ++tc) {
        int n = 2 + rng() % 5, C = 1 + rng() % 5, m = 1 + rng() % 10;
        vector<array<int, 3>> es(m);
        for (auto& e : es) {
            int u = rng() % n, v = rng() % n;
            e = {u, v, (int)(rng() % C)};
        }
        int brute = 0;
        for (int mask = 0; mask < (1 << m); ++mask) {
            int sz = __builtin_popcount(mask);
            if (sz <= brute) continue;
            vector<int> fa(n), used_c(C);
            iota(fa.begin(), fa.end(), 0);
            function<int(int)> f = [&](int x) { return fa[x] == x ? x : fa[x] = f(fa[x]); };
            bool ok = true;
            for (int i = 0; i < m && ok; ++i)
                if (mask >> i & 1) {
                    if (used_c[es[i][2]]++) ok = false;
                    int ru = f(es[i][0]), rv = f(es[i][1]);
                    if (ru == rv) ok = false;
                    else fa[ru] = rv;
                }
            if (ok) brute = sz;
        }
        auto chosen = matroid_inter_rainbow(n, C, es);
        assert((int)chosen.size() == brute);
    }

    // 7. BigInt vs __int128 (100 random tests + zero/carry edge cases)
    {
        assert((BigInt(0) + BigInt(0)).str() == "0");
        assert((BigInt("999999999") + BigInt(1)).str() == "1000000000");
        assert((BigInt("1000000000") - BigInt(1)).str() == "999999999");
        for (int tc = 0; tc < 100; ++tc) {
            unsigned long long a = ((unsigned long long)rng() << 32) | rng();
            unsigned long long b = ((unsigned long long)rng() << 32) | rng();
            if (a < b) swap(a, b);
            BigInt A(to_string(a)), B(to_string(b));
            auto to_str128 = [](__uint128_t x) {
                if (x == 0) return string("0");
                string s;
                while (x) s += char('0' + (int)(x % 10)), x /= 10;
                reverse(s.begin(), s.end());
                return s;
            };
            assert((A + B).str() == to_str128((__uint128_t)a + b));
            assert((A - B).str() == to_str128((__uint128_t)a - b));
            assert((A * B).str() == to_str128((__uint128_t)a * b));
            int d = 1 + rng() % 1000000;
            auto [q, r] = A.divmod(d);
            assert(q.str() == to_str128(a / d) && r == (int)(a % d));
        }
    }

    // 8. Schreier-Sims, RSK vs brute LNDS, Gray code
    {
        assert(schreier_sims_order(4, {{1, 0, 2, 3}, {1, 2, 3, 0}}) == 24);
        assert(schreier_sims_order(4, {{1, 2, 0, 3}, {0, 2, 3, 1}}) == 12); // A_4
        assert(schreier_sims_order(5, {{1, 2, 3, 4, 0}, {0, 4, 3, 2, 1}}) == 10); // D_5
        assert(schreier_sims_order(3, {}) == 1);
        for (int tc = 0; tc < 50; ++tc) {
            int n = 1 + rng() % 15;
            vector<int> a(n), dp(n, 1);
            for (int& x : a) x = rng() % 10;
            int best = 1;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j)
                    if (a[j] <= a[i]) dp[i] = max(dp[i], dp[j] + 1), best = max(best, dp[i]);
            assert((int)rsk_tableau(a)[0].size() == best);
        }
        for (unsigned long long i = 0; i < 256; ++i) {
            assert(gray_decode(gray_encode(i)) == i);
            assert(__builtin_popcountll(gray_encode(i) ^ gray_encode(i + 1)) == 1);
        }
    }

    // 9. 回归测试：Min_25 n=0、PN 大模、kth_residue k=0、Garner 64 位模/大 M、
    //    Stirling/Bell/Bernoulli/Partition 64 位模、det/char_poly 63 位模与 n=0 mod=1、RSK INT_MIN
    {
        assert(min25_solve(0) == 0);
        {
            ll mod = 1000000000003LL;
            auto f_pe = [&](ll p, int e) { return e == 1 ? p : 1000000000000LL; };
            auto g_pe = [](ll p, int e) {
                ll r = 1;
                for (int i = 0; i < e; ++i) r *= p;
                return r;
            };
            auto sum_g = [&](ll x) { return x * (x + 1) / 2 % mod; };
            assert(pn_sieve(36, mod, f_pe, g_pe, sum_g) == 335);
        }
        assert(kth_residue(0, 0, 7) == -1);
        assert(kth_residue(0, 2, 7) == -1);
        assert(kth_residue(0, 1, 7) != -1 && pow_mod(kth_residue(0, 1, 7), 0, 7) == 1);
        assert(garner_mod({1}, {LLONG_MAX}, 1000000007LL) == 1);
        assert(garner_mod({0, 3}, {3, 7000000000000000001LL}, 1000000007LL) == 3);
        assert(garner_mod({1, LLONG_MIN}, {3, 5}, 100) == 7);
        {
            vector<ll> ms = {2500000001LL, 2500000009LL, 2500000033LL};
            i128 X = (i128)2000000000LL * ms[0] + (i128)20 * ms[0] * ms[1];
            ll M = 6000000000000000000LL;
            vector<ll> rs = {(ll)(X % ms[0]), (ll)(X % ms[1]), (ll)(X % ms[2])};
            assert(garner_mod(rs, ms, M) == (ll)(X % M));
        }
        {
            vector<ll> ms = {4000000000000000003LL, 10007LL, 6000000000000000007LL};
            ll t1 = 9999;
            i128 X = (ms[0] - 1) + (i128)t1 * ms[0];
            vector<ll> rs = {(ll)(X % ms[0]), (ll)(X % ms[1]), (ll)(X % ms[2])};
            assert(garner_mod(rs, ms, 1000000007LL) == (ll)(X % 1000000007LL));
        }
        assert(partition_numbers(128, 4000000007LL)[128] == 351078593LL);
        assert(partition_numbers(11, 1000000000000000003LL)[11] == 56);
        {
            static ll s1[STIR_N][STIR_N];
            stirling(21, 1000000000000000003LL, 1, s1);
            assert(s1[21][3] == 803759753640703961LL);
            ll P63 = 9000000000000000041LL;
            assert(bell_numbers(26, P63)[26] == 4631246523618756069LL);
            assert(bernoulli_numbers(7, P63)[7] == 0);
            static ll M0[CP_N][CP_N];
            assert(det_any_mod(M0, 0, 1) == 0);
            M0[0][0] = 5000000000000000000LL, M0[0][1] = 1;
            M0[1][0] = 1, M0[1][1] = 2;
            assert(det_any_mod(M0, 2, P63) == 999999999999999958LL);
            ll src[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 10}};
            for (int i = 0; i < 3; ++i) copy_n(src[i], 3, M0[i]);
            auto cp = char_poly(M0, 3, P63);
            assert(cp[0] == 3 && cp[1] == P63 - 12 && cp[2] == P63 - 16 && cp[3] == 1);
        }
        assert((rsk_tableau({INT_MIN}) == vector<vector<int>>{{INT_MIN}}));
        auto t_rsk = rsk_tableau({INT_MIN, 5, INT_MIN});
        int tot_rsk = 0;
        for (auto& row : t_rsk) tot_rsk += (int)row.size();
        assert(tot_rsk == 3);
        assert(BigInt("+123456789").str() == "123456789");
        assert(BigInt("+1234567890").str() == "1234567890");
        assert(BigInt("+0").str() == "0");
    }
}
