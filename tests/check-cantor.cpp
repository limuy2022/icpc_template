#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/15-data-structures/fenwick.cpp"
#include "templates/08-counting/cantor.cpp"
#include "templates/08-counting/cantor-multiset.cpp"
#include "templates/08-counting/cantor-multiset-any.cpp"

int main() {
    mt19937_64 rng(20261218);

    // 1. 普通康托展开：n = 0 边界与 n = 1..7 全量穷举对拍
    {
        int p[10]{}, out[10]{};
        assert(Cantor::cantor_mod(0, p, 998244353) == 0);
        assert(Cantor::inv_cantor(0, 0, out));
        assert(!Cantor::inv_cantor(0, 1, out));
        assert(!Cantor::inv_cantor(0, -1, out));
    }

    for (int n = 1; n <= 7; ++n) {
        vector<int> p(n + 1), c(n + 1), back(n + 1), out(n + 1);
        iota(p.begin() + 1, p.end(), 1);
        ll rk = 0;
        do {
            assert(Cantor::cantor_mod(n, p.data(), 1000000007) == rk);
            assert(Cantor::cantor_mod(n, p.data(), 12) == rk % 12);
            assert(Cantor::cantor_mod(n, p.data(), 1) == 0);
            Cantor::perm_to_lehmer(n, p.data(), c.data());
            Cantor::lehmer_to_perm(n, c.data(), back.data());
            for (int i = 1; i <= n; ++i) assert(back[i] == p[i]);
            assert(Cantor::inv_cantor(n, rk, out.data()));
            for (int i = 1; i <= n; ++i) assert(out[i] == p[i]);
            ++rk;
        } while (next_permutation(p.begin() + 1, p.end()));
        assert(!Cantor::inv_cantor(n, -1, out.data()));
        assert(!Cantor::inv_cantor(n, rk, out.data()));
        assert(!Cantor::inv_cantor(n, rk + 5, out.data()));
    }

    // 2. 阶乘进制加减与偏移对拍（n = 1..6）
    for (int n = 1; n <= 6; ++n) {
        ll fac = 1;
        for (int i = 1; i <= n; ++i) fac *= i;
        vector<int> p1(n + 1), p2(n + 1), c1(n + 1), c2(n + 1), res(n + 1), perm(n + 1);
        for (int tc = 0; tc < 80; ++tc) {
            ll r1 = (ll)(rng() % fac), r2 = (ll)(rng() % fac);
            assert(Cantor::inv_cantor(n, r1, p1.data()));
            assert(Cantor::inv_cantor(n, r2, p2.data()));
            Cantor::perm_to_lehmer(n, p1.data(), c1.data());
            Cantor::perm_to_lehmer(n, p2.data(), c2.data());

            int carry = Cantor::lehmer_add(n, c1.data(), c2.data(), res.data());
            assert(carry == (r1 + r2 >= fac));
            Cantor::lehmer_to_perm(n, res.data(), perm.data());
            assert(Cantor::cantor_mod(n, perm.data(), 1000000007) == (r1 + r2) % fac);

            int borrow = Cantor::lehmer_sub(n, c1.data(), c2.data(), res.data());
            assert(borrow == (r1 < r2));
            Cantor::lehmer_to_perm(n, res.data(), perm.data());
            assert(Cantor::cantor_mod(n, perm.data(), 1000000007) ==
                   (r1 - r2 + fac) % fac);

            // 原地加减
            auto tmp = c1;
            assert(Cantor::lehmer_add(n, tmp.data(), c2.data(), tmp.data()) == carry);
            assert(Cantor::lehmer_sub(n, tmp.data(), c2.data(), tmp.data()) == carry);
            assert(tmp == c1);

            // 偏移（含正负与跨多圈）
            ll ds[] = {0, 1, -1, fac, -fac, (ll)(rng() % 500) - 250};
            for (ll d : ds) {
                auto sc = c1;
                ll wrap = Cantor::lehmer_shift(n, sc.data(), d);
                ll expect_wrap = (ll)floor_div((i128)r1 + d, fac);
                ll expect_rk = (ll)(((i128)r1 + d) - (i128)expect_wrap * fac);
                assert(wrap == expect_wrap);
                Cantor::lehmer_to_perm(n, sc.data(), perm.data());
                assert(Cantor::cantor_mod(n, perm.data(), 1000000007) == expect_rk);
            }
        }
    }

    // 3. 普通康托展开大 n 验证（互逆 + 大偏移 + 大 n 逆康托）
    {
        int n = 5000;
        vector<int> p(n + 1), c1(n + 1), c2(n + 1), sum(n + 1), back(n + 1);
        iota(p.begin() + 1, p.end(), 1);
        shuffle(p.begin() + 1, p.end(), rng);
        Cantor::perm_to_lehmer(n, p.data(), c1.data());
        Cantor::lehmer_to_perm(n, c1.data(), back.data());
        assert(back == p);

        shuffle(p.begin() + 1, p.end(), rng);
        Cantor::perm_to_lehmer(n, p.data(), c2.data());
        Cantor::lehmer_add(n, c1.data(), c2.data(), sum.data());
        Cantor::lehmer_sub(n, sum.data(), c2.data(), back.data());
        assert(back == c1);

        auto sc = c1;
        ll d = 1000000000000000000LL;
        assert(Cantor::lehmer_shift(n, sc.data(), d) == 0);
        assert(Cantor::lehmer_shift(n, sc.data(), -d) == 0);
        assert(sc == c1);

        ll big_k = 123456789012345678LL;
        assert(Cantor::inv_cantor(n, big_k, back.data()));
        assert(Cantor::cantor_mod(n, back.data(), 1000000007) == big_k % 1000000007);
    }

    // 4. 多重集康托展开：小规模全量穷举对拍（质数模、合数模、逆变换）
    vector<vector<int>> multisets = {
        {1},
        {1, 1, 1, 1},
        {1, 1, 2, 2, 2},
        {1, 1, 3, 5, 5, 5},
        {1, 2, 3, 4, 5},
        {1, 1, 2, 2, 3, 3, 4},
    };
    ll test_mods[] = {1, 2, 4, 6, 12, 17, 36, 100, 360, 1000000007};
    for (auto base : multisets) {
        int n = (int)base.size();
        int m = *max_element(base.begin(), base.end());
        vector<int> a(n + 1), init_cnt(m + 1, 0), out(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = base[i - 1], ++init_cnt[a[i]];
        ll rk = 0;
        do {
            assert(MultisetCantor::rank_prime(n, a.data(), m, 1000000007) == rk);
            assert(MultisetCantor::rank_prime(n, a.data(), m, 17) == rk % 17);
            for (ll mod : test_mods)
                assert(MultisetCantorAny::rank_any(n, a.data(), m, mod) == rk % mod);
            assert(MultisetCantor::kth_perm(n, init_cnt.data(), m, rk, out.data()));
            for (int i = 1; i <= n; ++i) assert(out[i] == a[i]);
            ++rk;
        } while (next_permutation(a.begin() + 1, a.end()));
        assert(!MultisetCantor::kth_perm(n, init_cnt.data(), m, -1, out.data()));
        assert(!MultisetCantor::kth_perm(n, init_cnt.data(), m, rk, out.data()));
    }

    // 5. 多重集康托展开：大组合数防溢出（C(60, 30) 与 C(200, 100)）
    {
        int init_cnt[3] = {0, 30, 30}, out[65]{};
        ll c60_30 = 118264581564861424LL; // C(60, 30)
        assert(!MultisetCantor::kth_perm(60, init_cnt, 2, c60_30, out));
        ll ks[] = {0, 1, 123456789012345LL, c60_30 - 1};
        for (ll k : ks) {
            assert(MultisetCantor::kth_perm(60, init_cnt, 2, k, out));
            assert(MultisetCantor::rank_prime(60, out, 2, 1000000007) == k % 1000000007);
            assert(MultisetCantorAny::rank_any(60, out, 2, 1000000007) == k % 1000000007);
            assert(MultisetCantorAny::rank_any(60, out, 2, 1000000000) == k % 1000000000);
            assert(MultisetCantorAny::rank_any(60, out, 2, 720720) == k % 720720);
        }
    }
    {
        int init_cnt[3] = {0, 100, 100}, out[205]{};
        ll ks[] = {0, 123456789012345678LL, 1000000000000000000LL};
        for (ll k : ks) {
            assert(MultisetCantor::kth_perm(200, init_cnt, 2, k, out));
            assert(MultisetCantor::rank_prime(200, out, 2, 1000000007) == k % 1000000007);
            assert(MultisetCantorAny::rank_any(200, out, 2, 1000000000) == k % 1000000000);
        }
    }

    // 6. 大规模随机多重集：质数模与合数模 CRT 一致性验证
    {
        int n = 2000, m = 300;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = 1 + (int)(rng() % m);
        ll p1 = 10007, p2 = 10009, prod = p1 * p2;
        ll r_prod = MultisetCantorAny::rank_any(n, a.data(), m, prod);
        assert(r_prod % p1 == MultisetCantor::rank_prime(n, a.data(), m, p1));
        assert(r_prod % p2 == MultisetCantor::rank_prime(n, a.data(), m, p2));
        assert(MultisetCantorAny::rank_any(n, a.data(), m, 998244353) ==
               MultisetCantor::rank_prime(n, a.data(), m, 998244353));
    }

    // 7. P2 回归测试：大合数模 > LLONG_MAX / 2 模加不溢出
    {
        int a[23] = {0, 5, 3, 1, 2, 4, 6, 7, 8, 9, 10, 11,
                     12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22};
        assert(MultisetCantorAny::rank_any(22, a, 22, 5000000000000000000LL) ==
               4229572703191040000LL);
    }
}
