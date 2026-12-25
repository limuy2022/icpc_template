#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/10-gaussian-elimination/real-gauss.cpp"
#include "templates/10-gaussian-elimination/modular-gauss.cpp"
#include "templates/10-gaussian-elimination/xor-gauss.cpp"
#include "templates/11-fft/fft.cpp"
#include "templates/11-fft/integer-convolution.cpp"
#include "templates/11-fft/ntt.cpp"
#include "templates/12-xor-basis/xor-basis.cpp"
#include "templates/12-xor-basis/prefix-xor-basis.cpp"
#include "templates/12-xor-basis/xor-basis-intersect.cpp"
#include "templates/12-xor-basis/xor-basis-recon.cpp"
#include "templates/12-xor-basis/bitset-xor-basis.cpp"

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
        vector<u64> raw;
        for (int j = 0, n = rng() % 11; j < n; ++j) {
            u64 x = rng() % 128;
            raw.push_back(x);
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

        // 对拍：原 n 个元素所有子集（含重复）的第 k 大
        {
            int rn = (int)raw.size();
            vector<u64> all_desc, ne_desc;
            for (int mask = 0; mask < (1 << rn); ++mask) {
                u64 s = 0;
                for (int i = 0; i < rn; ++i)
                    if (mask >> i & 1) s ^= raw[i];
                all_desc.push_back(s);
                if (mask) ne_desc.push_back(s);
            }
            sort(all_desc.rbegin(), all_desc.rend());
            sort(ne_desc.rbegin(), ne_desc.rend());
            for (int k = 0; k < (int)all_desc.size(); ++k)
                assert(basis.kth_max_all(rn, k, val, false) && val == all_desc[k]);
            assert(!basis.kth_max_all(rn, all_desc.size(), val, false));
            for (int k = 0; k < (int)ne_desc.size(); ++k)
                assert(basis.kth_max_all(rn, k, val, true) && val == ne_desc[k]);
            assert(!basis.kth_max_all(rn, ne_desc.size(), val, true));
        }

        // 对拍：PrefixBasis（静态区间 / 在线最大权 / 离线删除）
        {
            int m = 1 + rng() % 10;
            vector<u64> vals(m + 1);
            vector<PrefixBasis> pre(m + 1);
            for (int i = 1; i <= m; ++i) {
                vals[i] = rng() % 128;
                pre[i] = pre[i - 1];
                pre[i].insert(vals[i], i);
            }
            for (int l = 1; l <= m; ++l) {
                XorBasis ref;
                for (int r = l; r <= m; ++r) {
                    ref.insert(vals[r]);
                    u64 qx = rng() % 128;
                    assert(pre[r].rank(l) == ref.rank);
                    assert(pre[r].max_xor(l, qx) == ref.max_xor(qx));
                    assert(pre[r].contains(l, qx) == ref.contains(qx));
                }
            }
            // 在线最大权（含负权极大基）与排序贪心对拍
            PrefixBasis wb;
            vector<pair<ll, u64>> items;
            for (int i = 0; i < m; ++i) {
                u64 x = rng() % 128;
                ll w = (ll)(int)(rng() % 41) - 20;
                wb.insert(x, w);
                items.push_back({w, x});
            }
            sort(items.rbegin(), items.rend());
            XorBasis greed;
            ll greed_sum = 0;
            for (auto [w, x] : items)
                if (greed.insert(x)) greed_sum += w;
            assert(wb.sum == greed_sum);
            // 离线删除对拍
            int T = m + 3;
            vector<vector<pair<u64, int>>> add(T + 1);
            vector<tuple<u64, int, int>> segs;
            for (int i = 0; i < m; ++i) {
                int s = 1 + rng() % T, e = s + rng() % (T - s + 1);
                u64 x = rng() % 128;
                add[s].push_back({x, e});
                segs.push_back({x, s, e});
            }
            PrefixBasis db;
            for (int t = 1; t <= T; ++t) {
                for (auto [x, e] : add[t]) db.insert(x, e);
                XorBasis alive;
                for (auto [x, s, e] : segs)
                    if (s <= t && t < e) alive.insert(x);
                assert(db.rank(t + 1) == alive.rank);
                assert(db.max_xor(t + 1) == alive.max_xor());
            }
        }

        // 对拍：线性基求交 intersect(A, B)
        {
            XorBasis A, B;
            set<u64> sa{0}, sb{0};
            for (int j = 0, na = rng() % 8; j < na; ++j) {
                u64 x = rng() % 128;
                A.insert(x);
                auto prev = sa;
                for (u64 y : prev) sa.insert(x ^ y);
            }
            for (int j = 0, nb = rng() % 8; j < nb; ++j) {
                u64 x = rng() % 128;
                B.insert(x);
                auto prev = sb;
                for (u64 y : prev) sb.insert(x ^ y);
            }
            set<u64> inter;
            for (u64 x : sa)
                if (sb.count(x)) inter.insert(x);
            XorBasis C = intersect(A, B);
            assert((1ULL << C.rank) == inter.size());
            assert(C.max_xor() == *inter.rbegin());
            for (u64 x = 0; x < 128; ++x)
                assert(C.contains(x) == bool(inter.count(x)));
        }

        // 对拍：带方案还原 ReconBasis
        {
            ReconBasis rb;
            XorBasis ref;
            int m = rng() % 12;
            vector<u64> arr(m);
            for (int i = 0; i < m; ++i) {
                arr[i] = rng() % 128;
                assert(rb.insert(arr[i], i + 10) == ref.insert(arr[i]));
            }
            vector<int> out;
            for (u64 x = 0; x < 128; ++x) {
                bool ok = rb.recon(x, out);
                assert(ok == ref.contains(x));
                if (ok) {
                    u64 acc = 0;
                    set<int> used;
                    for (int idx : out) {
                        assert(idx >= 10 && idx < 10 + m && used.insert(idx).second);
                        acc ^= arr[idx - 10];
                    }
                    assert(acc == x);
                }
            }
        }

        // 对拍：大位宽 BitBasis（含高位与多测 clear）
        if (trial < 40) {
            static BitBasis bb;
            bb.clear();
            int m = rng() % 8;
            vector<BitBasis::BS> vecs(m);
            for (int i = 0; i < m; ++i) {
                for (int k = 0; k < 6; ++k) vecs[i].flip(rng() % BIT_B);
                bb.insert(vecs[i]);
            }
            auto bs_less = [](const BitBasis::BS& u, const BitBasis::BS& v) {
                for (int b = BIT_B - 1; b >= 0; --b)
                    if (u[b] != v[b]) return u[b] < v[b];
                return false;
            };
            BitBasis::BS qx;
            for (int k = 0; k < 6; ++k) qx.flip(rng() % BIT_B);
            BitBasis::BS best_max = qx, best_min = qx;
            for (int mask = 0; mask < (1 << m); ++mask) {
                BitBasis::BS cur;
                for (int i = 0; i < m; ++i)
                    if (mask >> i & 1) cur ^= vecs[i];
                assert(bb.contains(cur));
                BitBasis::BS cand = cur ^ qx;
                if (bs_less(best_max, cand)) best_max = cand;
                if (bs_less(cand, best_min)) best_min = cand;
            }
            assert(bb.max_xor(qx) == best_max);
            assert(bb.min_xor(qx) == best_min);
        }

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

    // 64 位满秩边界测试：ReconBasis 与 intersect
    ReconBasis full_rb;
    XorBasis full_a, full_b;
    for (int b = 0; b < 64; ++b) {
        u64 v = 1ULL << b;
        assert(full_rb.insert(v, b));
        assert(full_a.insert(v));
        assert(full_b.insert(v));
    }
    assert(!full_rb.insert(123456789ULL, 64));
    vector<int> out;
    u64 target = 0xDEADBEEFCAFEBABEULL;
    assert(full_rb.recon(target, out));
    u64 got = 0;
    for (int b : out) got ^= (1ULL << b);
    assert(got == target);
    XorBasis full_inter = intersect(full_a, full_b);
    assert(full_inter.rank == 64 && full_inter.contains(target));

    // kth_max_all 边界测试：n=0、n=64 满秩、n=128、大 n (n-cnt >= 128)
    XorBasis empty_b;
    empty_b.build();
    u64 kv = 123;
    assert(empty_b.kth_max_all(0, 0, kv, false) && kv == 0);
    assert(!empty_b.kth_max_all(0, 1, kv, false));
    assert(!empty_b.kth_max_all(0, 0, kv, true));
    full_a.build();
    assert(full_a.kth_max_all(64, 0, kv, false) && kv == ~0ULL);
    assert(full_a.kth_max_all(64, ~0ULL, kv, false) && kv == 0);
    assert(!full_a.kth_max_all(64, ~0ULL, kv, true));
    assert(full_a.kth_max_all(128, ~(u128)0, kv, false) && kv == 0);
    assert(!full_a.kth_max_all(128, ~(u128)0, kv, true));
    assert(full_a.kth_max_all(100000, 1000000000000000000ULL, kv, true) && kv == ~0ULL);

    // 回归测试：real_gauss 良态小系数不跳过；PrefixBasis LLONG_MAX 不溢出；XorBasis kth 满值不回绕
    {
        static long double m1[2][REAL_GN + 1] = {{1, 0, 1e10L}, {5e-10L, 1, 5}};
        long double a1[2];
        assert(real_gauss(m1, 2, 2, a1) == 2);
        assert(fabsl(a1[0] - 1e10L) < 1e-6L && fabsl(a1[1]) < 1e-6L);
        static long double m2[2][REAL_GN + 1] = {{1, 1e10L}, {5e-10L, 5}};
        long double a2[1];
        assert(real_gauss(m2, 2, 1, a2) == 1 && fabsl(a2[0] - 1e10L) < 1e-6L);

        PrefixBasis pb;
        pb.insert(1, LLONG_MAX);
        pb.insert(2, LLONG_MAX);
        assert(pb.max_xor(LLONG_MAX) == 3 && pb.sum == (i128)LLONG_MAX * 2);

        XorBasis xb;
        xb.insert(5), xb.build();
        assert(!xb.kth(~(u128)0, kv, true));
        assert(!empty_b.kth(~(u128)0, kv, true));
    }
}
