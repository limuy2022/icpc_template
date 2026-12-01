#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/06-geometry/point.cpp"
#include "templates/10-gaussian-elimination/real-gauss.cpp"
#include "templates/10-gaussian-elimination/modular-gauss.cpp"
#include "templates/10-gaussian-elimination/xor-gauss.cpp"
#include "templates/11-fft/fft.cpp"
#include "templates/11-fft/integer-convolution.cpp"
#include "templates/12-xor-basis/xor-basis.cpp"
#include "templates/12-xor-basis/kth-xor.cpp"

int main() {
    mt19937 rng(1011);
    for (int trial = 0; trial < 250; ++trial) {
        vector<ll> a(1 + rng() % 20), b(1 + rng() % 20);
        for (ll& x : a) x = int(rng() % 201) - 100;
        for (ll& x : b) x = int(rng() % 201) - 100;
        vector<ll> product(a.size() + b.size() - 1);
        for (size_t i = 0; i < a.size(); ++i)
            for (size_t j = 0; j < b.size(); ++j) product[i + j] += a[i] * b[j];
        assert(convolution_fft(a, b) == product);

        XorBasis basis, other;
        set<u64> nonempty;
        for (int j = 0, n = rng() % 12; j < n; ++j) {
            u64 x = rng() % 128;
            (j % 2 ? basis : other).insert(x);
            auto previous = nonempty;
            nonempty.insert(x);
            for (u64 y : previous) nonempty.insert(x ^ y);
        }
        basis.merge(other);
        auto all = nonempty;
        all.insert(0);
        assert(basis.min_xor() == 0 && basis.max_xor() == *all.rbegin());
        for (u64 x = 0; x < 128; ++x) assert(basis.contains(x) == bool(all.count(x)));
        u64 index = 0;
        for (u64 value : all) assert(basis.kth(index++) == value);
        assert(!basis.kth(index));
        index = 0;
        for (u64 value : nonempty) assert(basis.kth(index++, true) == value);
        assert(!basis.kth(index, true));

        int n = 1 + rng() % 7;
        vector<bitset<XOR_VARIABLES + 1>> equations(1 + rng() % 9);
        vector<vector<ll>> binary(equations.size(), vector<ll>(n + 1));
        for (size_t i = 0; i < equations.size(); ++i)
            for (int j = 0; j <= n; ++j) equations[i][j] = binary[i][j] = rng() % 2;
        auto valid = [&](int mask) {
            for (auto row : equations) {
                bool parity = false;
                for (int j = 0; j < n; ++j) parity ^= row[j] && (mask >> j & 1);
                if (parity != row[n]) return false;
            }
            return true;
        };
        int solutions = 0;
        for (int mask = 0; mask < (1 << n); ++mask) solutions += valid(mask);
        auto xs = xor_gauss(equations, n);
        auto ms = mod_gauss(binary, n, 2);
        assert(xs.consistent == bool(solutions) && ms.consistent == bool(solutions));
        if (solutions) {
            assert(valid(xs.solution.to_ulong()) && solutions == (1 << (n - xs.rank)));
            int mask = 0;
            for (int j = 0; j < n; ++j) mask |= ms.solution[j] << j;
            assert(valid(mask) && solutions == (1 << (n - ms.rank)));
            for (const auto& direction : ms.nullspace) {
                int translated = mask;
                for (int j = 0; j < n; ++j) translated ^= direction[j] << j;
                assert(valid(translated));
            }
        }

        vector<vector<ld>> real(1 + rng() % 8, vector<ld>(n + 1));
        for (auto& row : real)
            for (ld& x : row) x = int(rng() % 11) - 5;
        for (auto& row : real) {
            row[n] = 0;
            for (int j = 0; j < n; ++j) row[n] += row[j] * (j - 3);
        }
        auto rs = real_gauss(real, n);
        assert(rs.consistent && rs.nullspace.size() == size_t(n - rs.rank));
        for (const auto& row : real) {
            assert(fabsl(inner_product(row.begin(), row.begin() + n,
                                       rs.solution.begin(), 0.L) -
                         row[n]) < 1e-8L);
            for (const auto& direction : rs.nullspace)
                assert(fabsl(inner_product(row.begin(), row.begin() + n,
                                           direction.begin(), 0.L)) < 1e-8L);
        }
    }
    assert(!real_gauss({{0, 1}}, 1).consistent);
}
