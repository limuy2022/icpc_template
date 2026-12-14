#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/10-gaussian-elimination/real-gauss.cpp"
#include "templates/10-gaussian-elimination/modular-gauss.cpp"
#include "templates/10-gaussian-elimination/xor-gauss.cpp"
#include "templates/11-fft/fft.cpp"
#include "templates/11-fft/integer-convolution.cpp"
#include "templates/11-fft/ntt.cpp"
#include "templates/12-xor-basis/xor-basis.cpp"

int main() {
    mt19937 rng(1011);
    for (int trial = 0; trial < 250; ++trial) {
        vector<ll> a(1 + rng() % 20), b(1 + rng() % 20);
        vector<int> na(a.size()), nb(b.size());
        for (size_t i = 0; i < a.size(); ++i) {
            a[i] = int(rng() % 201) - 100;
            na[i] = (int)((a[i] % NTT_MOD + NTT_MOD) % NTT_MOD);
        }
        for (size_t i = 0; i < b.size(); ++i) {
            b[i] = int(rng() % 201) - 100;
            nb[i] = (int)((b[i] % NTT_MOD + NTT_MOD) % NTT_MOD);
        }
        vector<ll> product(a.size() + b.size() - 1);
        for (size_t i = 0; i < a.size(); ++i)
            for (size_t j = 0; j < b.size(); ++j) product[i + j] += a[i] * b[j];
        assert(convolution_fft(a, b) == product);
        auto nc = convolution_ntt(na, nb);
        assert(nc.size() == product.size());
        for (size_t i = 0; i < product.size(); ++i)
            assert(nc[i] == (int)((product[i] % NTT_MOD + NTT_MOD) % NTT_MOD));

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
        basis.build();
        auto all = nonempty;
        all.insert(0);
        assert(basis.min_xor() == 0 && basis.max_xor() == *all.rbegin());
        for (u64 x = 0; x < 128; ++x) assert(basis.contains(x) == bool(all.count(x)));
        u64 index = 0, val = 0;
        for (u64 value : all) assert(basis.kth(index++, val) && val == value);
        assert(!basis.kth(index, val));
        index = 0;
        for (u64 value : nonempty) assert(basis.kth(index++, val, true) && val == value);
        assert(!basis.kth(index, val, true));

        int n = 1 + rng() % 7;
        vector<bitset<XOR_N + 1>> equations(1 + rng() % 9);
        static ll binary[10][MOD_GN + 1];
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
        auto eq_copy = equations;
        bitset<XOR_N> xans;
        ll mans[8];
        int xr = xor_gauss(eq_copy.data(), eq_copy.size(), n, xans);
        int mr = mod_gauss(binary, equations.size(), n, 2, mans);
        assert((xr != -1) == bool(solutions) && (mr != -1) == bool(solutions));
        if (solutions) {
            assert(valid(xans.to_ulong()) && solutions == (1 << (n - xr)));
            int mask = 0;
            for (int j = 0; j < n; ++j) mask |= mans[j] << j;
            assert(valid(mask) && solutions == (1 << (n - mr)));
        }

        vector<vector<long double>> real(1 + rng() % 8, vector<long double>(n + 1));
        for (auto& row : real)
            for (long double& x : row) x = int(rng() % 11) - 5;
        for (auto& row : real) {
            row[n] = 0;
            for (int j = 0; j < n; ++j) row[n] += row[j] * (j - 3);
        }
        long double rans[8];
        static long double mat[8][REAL_GN + 1];
        for (int i = 0; i < (int)real.size(); i++)
            copy_n(real[i].data(), n + 1, mat[i]);
        int rr = real_gauss(mat, real.size(), n, rans);
        assert(rr != -1);
        for (const auto& row : real) {
            assert(fabsl(inner_product(row.begin(), row.begin() + n, rans, 0.L) -
                         row[n]) < 1e-7L);
        }
    }
    long double tmp[1], bad[1][REAL_GN + 1] = {{0, 1}};
    assert(real_gauss(bad, 1, 1, tmp) == -1);
}
