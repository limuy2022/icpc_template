#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/05-number-theory/miller-rabin.cpp"
#include "templates/05-number-theory/pollard-rho.cpp"
#include "templates/05-number-theory/linear-sieve.cpp"
#include "templates/05-number-theory/dujiao-sieve.cpp"
#include "templates/05-number-theory/lucy-sieve.cpp"
#include "templates/05-number-theory/bsgs.cpp"
#include "templates/05-number-theory/tonelli-shanks.cpp"
#include "templates/05-number-theory/divisor-sum.cpp"
#include "templates/05-number-theory/floor-sum.cpp"
#include "templates/05-number-theory/extended-crt.cpp"
#include "templates/05-number-theory/linear-congruence.cpp"
#include "templates/05-number-theory/continued-fraction.cpp"
#include "templates/05-number-theory/farey.cpp"
#include "templates/05-number-theory/lucas.cpp"
#include "templates/05-number-theory/prime-power-binom.cpp"
#include "templates/05-number-theory/multiplicative-order.cpp"
#include "templates/05-number-theory/pell.cpp"

int main() {
    linear_sieve(20);
    dujiao_init();
    ll count = 0, phi_sum = 0, mu_sum = 0;
    for (ll n = 1; n <= 400; ++n) {
        vector<u64> ref, actual;
        u64 left = n;
        for (u64 d = 2; d <= left; ++d)
            while (left % d == 0) {
                ref.push_back(d);
                left /= d;
            }
        bool prime = ref.size() == 1;
        count += prime;
        assert(is_prime(n) == prime && prime_count(n) == count);
        factor(n, actual);
        sort(actual.begin(), actual.end());
        assert(actual == ref);
        ll totient = 0, harmonic = 0;
        for (ll i = 1; i <= n; ++i) {
            totient += gcd(i, n) == 1;
            harmonic += n / i;
        }
        bool square = adjacent_find(ref.begin(), ref.end()) != ref.end();
        int mobius = square ? 0 : (ref.size() % 2 ? -1 : 1);
        if (n <= 20) assert(phi[n] == totient && mu[n] == mobius);
        phi_sum += totient;
        mu_sum += mobius;
        auto sums = dujiao_sum(n);
        assert(sums.first == phi_sum && sums.second == mu_sum);
        assert(divisor_sum(n) == harmonic);
    }
    vector<u64> factors;
    factor(4294967291ULL * 4294967279ULL, factors);
    sort(factors.begin(), factors.end());
    assert((factors == vector<u64>{4294967279ULL, 4294967291ULL}));

    for (ll mod = 1; mod <= 25; ++mod)
        for (ll a = 0; a < mod; ++a)
            for (ll b = 0; b < mod; ++b) {
                ll power = 1 % mod, exponent = 0;
                while (exponent <= mod && power != b) {
                    power = power * a % mod;
                    ++exponent;
                }
                assert(discrete_log(a, b, mod) == (exponent <= mod ? exponent : -1));
                auto [x0, period] = linear_congruence(a, b, mod);
                for (ll x = 0; x < mod; ++x)
                    assert((a * x % mod == b) == (x0 != -1 && x % period == x0));
                if (is_prime(mod)) {
                    ll root = sqrt_mod(b, mod);
                    bool exists = false;
                    for (ll x = 0; x < mod; ++x) exists |= x * x % mod == b;
                    assert(root == -1 ? !exists : root * root % mod == b);
                }
            }
    mt19937 rng(503);
    for (int trial = 0; trial < 1000; ++trial) {
        ll n = rng() % 30, m = 1 + rng() % 30, M = 1 + rng() % 30;
        ll a = int(rng() % 61) - 30, b = int(rng() % 61) - 30;
        ll sum = 0;
        for (ll i = 0; i < n; ++i) {
            ll value = a * i + b;
            sum += value / m - (value % m < 0);
        }
        assert(floor_sum(n, m, a, b) == sum);
        ll cr = norm(a, M), cM = M;
        bool merged = crt_merge(cr, cM, norm(b, m), m);
        ll limit = lcm(m, M), x = 0;
        for (; x < limit; ++x)
            if ((x - a) % M == 0 && (x - b) % m == 0) break;
        assert(merged == (x < limit));
        if (merged) assert(cr == x && cM == limit);
        auto [num, den] = convergent(continued_fraction(abs(a), m));
        assert(num * m == den * abs(a) && gcd((ll)num, (ll)den) == 1);
    }
    for (ll n = 1; n <= 20; ++n) {
        vector<pair<ll, ll>> ref;
        for (ll q = 1; q <= n; ++q)
            for (ll p = 0; p <= q; ++p)
                if (gcd(p, q) == 1) ref.emplace_back(p, q);
        sort(ref.begin(), ref.end(),
             [](auto a, auto b) { return a.first * b.second < b.first * a.second; });
        assert(farey(n) == ref);
    }
    for (ll p : {2, 3, 5, 7, 11}) {
        ll fac[11]{1}, ifac[11]{1};
        for (ll i = 1; i < p; ++i) {
            fac[i] = fac[i - 1] * i % p;
            ifac[i] = inverse(fac[i], p);
            ll order = 1, power = i;
            while (power != 1) {
                power = power * i % p;
                ++order;
            }
            vector<ll> divisors;
            for (ll d = 2; d < p; ++d)
                if ((p - 1) % d == 0 && is_prime(d)) divisors.push_back(d);
            assert(multiplicative_order(i, p, p - 1, divisors) == order);
        }
        PrimePowerBinom binom(p, p * p);
        vector<ll> row{1};
        for (int n = 0; n <= 40; ++n) {
            for (int k = 0; k <= n; ++k) {
                assert(lucas(n, k, p, fac, ifac) == row[k] % p);
                assert(binom.choose(n, k) == row[k] % (p * p));
            }
            row.push_back(0);
            for (int k = n + 1; k > 0; --k) row[k] += row[k - 1];
        }
    }
    for (ll d : {2, 3, 5, 6, 7, 13, 61}) {
        auto [x, y] = pell(d);
        assert(x != -1 && x * x - d * y * y == 1 && y > 0);
        if (y < 1000)
            for (ll k = 1; k < y; ++k) {
                ll value = d * k * k + 1, root = sqrtl(value);
                assert(root * root != value);
            }
    }
    // 回归测试：Pell 平方数/非正数/大数不除零或死循环；floor_sum 无 i128 中间溢出；杜教筛防卡哈希
    for (ll bad_d : {-5LL, 0LL, 1LL, 4LL, 3037000499LL * 3037000499LL})
        assert((pell(bad_d) == pair<i128, i128>{-1, -1}));
    assert(floor_sum(10000000000LL, 1, 3000000000000000000LL, 0) ==
           (i128)10000000000LL * 9999999999LL / 2 * 3000000000000000000LL);
    {
        dujiao_init();
        memo.reserve(1000);
        size_t B = memo.bucket_count();
        for (int k = 1; k <= 500; ++k) memo[(ll)B * k] = {0, 0};
        size_t max_b = 0;
        for (size_t i = 0; i < memo.bucket_count(); ++i)
            max_b = max(max_b, memo.bucket_size(i));
        assert(max_b < 50);
        dujiao_init();
    }
    // P2 回归测试：multiplicative_order 负极值、factor(0) 不递归、qpow(..., 1) == 0
    assert(multiplicative_order(LLONG_MIN, 5, 4, {2}) == 4);
    {
        vector<u64> zf;
        factor(0, zf);
        assert(zf.empty());
    }
    assert(qpow(5, 0, 1) == 0);
}
