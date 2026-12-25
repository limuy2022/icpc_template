#include <cassert>
#include <unistd.h>
#include "templates/02-common/forward-star.cpp"
#include "templates/02-common/fast-io-ternary.cpp"
#include "templates/20-search-dp/dlx.cpp"
#include "templates/20-search-dp/search-tricks.cpp"
#include "templates/20-search-dp/dp-opt.cpp"
#include "templates/20-search-dp/dp-knapsack-digit.cpp"
#include "templates/20-search-dp/dynamic-dp.cpp"
#include "templates/20-search-dp/plug-dp.cpp"

// Regression tests for P0-22, P0-23, P0-24, P1-1, P0-25, P0-26, P1-45
template <class Reader, class Fn>
static void run_with_stdin(const string& data, Fn&& fn) {
    int fds[2];
    assert(pipe(fds) == 0);
    assert(write(fds[1], data.data(), data.size()) == (ssize_t)data.size());
    close(fds[1]);
    int saved = dup(0);
    assert(saved >= 0 && dup2(fds[0], 0) >= 0);
    close(fds[0]);
    clearerr(stdin);
    auto r = make_unique<Reader>();
    fn(*r);
    assert(dup2(saved, 0) >= 0);
    close(saved);
    clearerr(stdin);
}

static void reg_fast_io_int_min() {
    const string inp = "-2147483648 2147483647 -9223372036854775808 9223372036854775807\n";
    auto verify = [&](auto& rd) {
        int a = 0, b = 0;
        long long c = 0, d = 0, extra = 0;
        assert(rd.read(a) && a == INT_MIN);
        assert(rd.read(b) && b == INT_MAX);
        assert(rd.read(c) && c == LLONG_MIN);
        assert(rd.read(d) && d == LLONG_MAX);
        assert(!rd.read(extra));
    };
    run_with_stdin<FastIO>(inp, verify);
    run_with_stdin<FastIn>(inp, verify);
}

static void reg_fast_io_eof_ff() {
    const string inp = "\xff 42 -7 - \xff 9\n";
    auto verify = [&](auto& rd) {
        int a = 0, b = 0, c = 0, extra = 0;
        assert(rd.read(a) && a == 42);
        assert(rd.read(b) && b == -7);
        assert(rd.read(c) && c == 9);
        assert(!rd.read(extra));
    };
    run_with_stdin<FastIO>(inp, verify);
    run_with_stdin<FastIn>(inp, verify);
}

static void reg_sliding_window_edge() {
    assert(sliding_window_min({3, 1, 2}, 0).empty());
    assert(sliding_window_min({3, 1, 2}, -2).empty());
    assert(sliding_window_min({3, 1, 2}, 4).empty());
    assert(sliding_window_min({}, 1).empty());
}

static long long brute_exact_k_subarrays(const vector<long long>& a, int K) {
    int n = (int)a.size();
    if (K <= 0) return 0;
    constexpr long long NEG = -(1LL << 60);
    vector<vector<long long>> d0(K + 1, vector<long long>(n + 1, NEG));
    vector<vector<long long>> d1(K + 1, vector<long long>(n + 1, NEG));
    for (int i = 0; i <= n; ++i) d0[0][i] = 0;
    for (int i = 1; i <= n; ++i)
        for (int k = 1; k <= K; ++k) {
            long long best = max(d1[k][i - 1], d0[k - 1][i - 1]);
            if (best > NEG) d1[k][i] = best + a[i - 1];
            d0[k][i] = max(d0[k][i - 1], d1[k][i]);
        }
    return d0[K][n];
}

static void reg_wqs_exact_k() {
    assert(wqs_max_k_subarrays({5, -10, -1}, 2) == 4);
    assert(wqs_max_k_subarrays({-1, -2}, 0) == 0);
    assert(wqs_max_k_subarrays({-1, -2}, 1) == -1);
    assert(wqs_max_k_subarrays({-1, -2}, 2) == -3);
    const long long B = 1000000000000LL;
    assert(wqs_max_k_subarrays({2 * B, -3 * B, 2 * B}, 1) == 2 * B);
    assert(wqs_max_k_subarrays({2 * B, -3 * B, 2 * B}, 2) == 4 * B);
    assert(wqs_max_k_subarrays({2 * B, -3 * B, 2 * B}, 3) == B);
    assert(wqs_max_k_subarrays({0, 0, 0}, 2) == 0);
    mt19937_64 r(2025);
    for (int tc = 0; tc < 120; ++tc) {
        int n = 1 + int(r() % 14), mode = tc % 5;
        vector<long long> a(n);
        for (auto& x : a) {
            if (mode == 0) x = int(r() % 21) - 10;
            else if (mode == 1) x = 1 + int(r() % 15);
            else if (mode == 2) x = -(1 + int(r() % 15));
            else if (mode == 3) x = (int(r() % 3) - 1) * (long long)(r() % 5);
            else x = (long long)(int(r() % 11) - 5) * B;
        }
        for (int k = 0; k <= n; ++k)
            assert(wqs_max_k_subarrays(a, k) == brute_exact_k_subarrays(a, k));
    }
}

static void reg_bounded_knapsack_zero_w() {
    assert(bounded_knapsack(5, {{2, 10, 2}, {3, 15, 1}}) == 25);
    assert(bounded_knapsack(5, {{0, 7, 2}}) == 14);
    assert(bounded_knapsack(5, {{2, 10, 2}, {0, 3, 1}}) == 23);
    assert(bounded_knapsack(5, {{0, -5, 10}, {2, 10, 1}}) == 10);
    assert(bounded_knapsack(5, {{2, 10, 0}, {0, 4, 2}}) == 8);
    assert(bounded_knapsack(0, {{0, 5, 3}, {1, 10, 2}}) == 15);
}

static void reg_mitm_overflow() {
    vector<long long> a = {
        6000000000000000000LL, 6000000000000000000LL,
        500000000000000000LL, 4LL};
    assert(mitm_max_subset(a, 6500000000000000004LL) == 6500000000000000004LL);
    vector<long long> b = {LLONG_MAX - 1, LLONG_MAX - 2, 1};
    assert(mitm_max_subset(b, LLONG_MAX) == LLONG_MAX);
}

int main() {
    mt19937 rng(2002);

    // 1. Ternary, sliding window, histogram vs brute (50 random tests + edge cases)
    {
        for (int tc = 0; tc < 50; ++tc) {
            double c = -8.0 + (rng() % 160) / 10.0;
            double x = ternary_max(-10.0, 10.0, [&](double t) { return -(t - c) * (t - c); });
            assert(fabs(x - c) < 1e-6);
            int n = 1 + rng() % 20, k = 1 + rng() % n;
            vector<int> a(n);
            for (int& v : a) v = int(rng() % 31) - 15;
            vector<int> exp_w;
            for (int i = 0; i + k <= n; ++i)
                exp_w.push_back(*min_element(a.begin() + i, a.begin() + i + k));
            assert(sliding_window_min(a, k) == exp_w);
            vector<int> h(n);
            for (int& v : h) v = rng() % 15;
            long long exp_h = 0;
            for (int l = 0; l < n; ++l) {
                int mn = h[l];
                for (int r = l; r < n; ++r) mn = min(mn, h[r]), exp_h = max(exp_h, 1LL * mn * (r - l + 1));
            }
            assert(largest_histogram(h) == exp_h);
        }
    }

    // 2. DLX exact cover vs 2^r brute force (50 random matrices, multi-test)
    for (int tc = 0; tc < 50; ++tc) {
        int rows = 1 + rng() % 8, cols = 1 + rng() % 6;
        vector<int> masks(rows);
        DLX::init(cols);
        for (int r = 0; r < rows; ++r) {
            vector<int> cs;
            for (int c = 0; c < cols; ++c)
                if (rng() % 3 == 0) masks[r] |= 1 << c, cs.push_back(c + 1);
            if (!cs.empty()) DLX::add_row(r + 1, cs);
        }
        bool brute_ok = false;
        int full = (1 << cols) - 1;
        for (int m = 1; m < (1 << rows); ++m) {
            int cov = 0;
            bool ok = true;
            for (int r = 0; r < rows; ++r)
                if (m >> r & 1) {
                    if (!masks[r] || (cov & masks[r])) ok = false;
                    cov |= masks[r];
                }
            if (ok && cov == full) { brute_ok = true; break; }
        }
        bool got = DLX::dance();
        assert(got == brute_ok);
        if (got) {
            int cov = 0;
            for (int r : DLX::ans) {
                assert((cov & masks[r - 1]) == 0);
                cov |= masks[r - 1];
            }
            assert(cov == full);
        }
    }

    // 3. MITM & Alpha-Beta vs brute (50 random tests)
    for (int tc = 0; tc < 50; ++tc) {
        int n = 1 + rng() % 12;
        vector<long long> a(n);
        for (auto& x : a) x = 1 + rng() % 20;
        long long cap = rng() % 80, brute = 0;
        for (int m = 0; m < (1 << n); ++m) {
            long long s = 0;
            for (int i = 0; i < n; ++i)
                if (m >> i & 1) s += a[i];
            if (s <= cap) brute = max(brute, s);
        }
        assert(mitm_max_subset(a, cap) == brute);

        // Random depth-3 game tree vs plain minimax
        int nodes = 1 + 3 + 9 + 27;
        vector<vector<int>> ch(nodes);
        vector<int> val(nodes);
        for (int i = 0; i < 13; ++i)
            for (int j = 1; j <= 3; ++j) ch[i].push_back(i * 3 + j);
        for (int i = 13; i < nodes; ++i) val[i] = int(rng() % 41) - 20;
        function<int(int, bool)> mm = [&](int u, bool mx) {
            if (ch[u].empty()) return val[u];
            int b = mx ? INT_MIN : INT_MAX;
            for (int v : ch[u]) b = mx ? max(b, mm(v, !mx)) : min(b, mm(v, !mx));
            return b;
        };
        static Graph tree;
        tree.init(nodes);
        int score[41] = {};
        for (int i = 0; i < nodes; i++) {
            for (int j : ch[i]) tree.add(i + 1, j + 1);
            score[i + 1] = val[i];
        }
        assert(alpha_beta(1, INT_MIN, INT_MAX, true, tree, score) == mm(0, true));
    }

    // 4. D&C DP, Slope Trick, WQS vs brute DP (50 random tests)
    for (int tc = 0; tc < 50; ++tc) {
        int n = 2 + rng() % 12, K = 1 + rng() % n;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = a[i - 1] + 1 + rng() % 5;
        auto cost = [&](int l, int r) { return (a[r] - a[l]) * (a[r] - a[l]); };
        auto got_dnc = dnc_dp(n, K, cost);
        constexpr long long INF = 1LL << 60;
        vector<vector<long long>> bdp(K + 1, vector<long long>(n + 1, INF));
        bdp[0][0] = 0;
        for (int k = 1; k <= K; ++k)
            for (int i = 1; i <= n; ++i)
                for (int j = 0; j < i; ++j)
                    bdp[k][i] = min(bdp[k][i], bdp[k - 1][j] + cost(j + 1, i));
        assert(got_dnc[n] == bdp[K][n]);

        // Slope trick vs value DP
        vector<long long> s(n);
        for (auto& x : s) x = rng() % 12;
        vector<long long> vals = s;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int V = (int)vals.size();
        vector<long long> vdp(V, 0);
        for (long long x : s) {
            long long mn = INF;
            for (int j = 0; j < V; ++j) mn = min(mn, vdp[j]), vdp[j] = mn + llabs(x - vals[j]);
        }
        assert(slope_trick_nondec(s) == *min_element(vdp.begin(), vdp.end()));

        // WQS vs O(n*K) brute DP for max sum of exactly K disjoint non-empty subarrays
        vector<long long> b(n);
        for (auto& x : b) x = int(rng() % 21) - 10;
        assert(wqs_max_k_subarrays(b, K) == brute_exact_k_subarrays(b, K));
    }

    // 5. Bounded knapsack vs 0-1 expanded brute + Digit DP vs brute
    for (int tc = 0; tc < 50; ++tc) {
        int V = 1 + rng() % 30, m = 1 + rng() % 6;
        vector<array<int, 3>> items(m);
        vector<long long> bdp(V + 1, 0);
        for (auto& it : items) {
            it = {1 + int(rng() % 8), 1 + int(rng() % 12), 1 + int(rng() % 5)};
            for (int c = 0; c < it[2]; ++c)
                for (int j = V; j >= it[0]; --j) bdp[j] = max(bdp[j], bdp[j - it[0]] + it[1]);
        }
        assert(bounded_knapsack(V, items) == bdp[V]);
    }
    for (int N : {0, 4, 62, 100, 624, 1500}) {
        int brute = 0;
        for (int i = 0; i <= N; ++i) {
            string s = to_string(i);
            if (s.find('4') == string::npos && s.find("62") == string::npos) ++brute;
        }
        assert(digit_dp_count(N) == brute);
    }

    // 6. Dynamic DP vs O(n) brute MIS (50 random updates) & Plug DP
    {
        int n = 12;
        vector<long long> w(n + 1);
        for (int i = 1; i <= n; ++i) w[i] = int(rng() % 21) - 5;
        DDP::build(1, 1, n, w.data());
        for (int op = 0; op < 60; ++op) {
            int pos = 1 + rng() % n;
            w[pos] = int(rng() % 21) - 5;
            DDP::update(1, 1, n, pos, w[pos]);
            long long f0 = 0, f1 = -(1LL << 55);
            for (int i = 1; i <= n; ++i) {
                long long nf0 = max(f0, f1), nf1 = f0 + w[i];
                f0 = nf0, f1 = nf1;
            }
            assert(DDP::query_all() == max(f0, f1));
        }
        assert(plug_dp_domino(3, 3) == 0 && plug_dp_domino(1, 2) == 1);
        assert(plug_dp_domino(2, 3) == 3 && plug_dp_domino(2, 4) == 5);
        assert(plug_dp_domino(3, 4) == 11 && plug_dp_domino(4, 4) == 36);
    }
    reg_fast_io_int_min();
    reg_fast_io_eof_ff();
    reg_sliding_window_edge();
    reg_wqs_exact_k();
    reg_bounded_knapsack_zero_w();
    reg_mitm_overflow();
    // P2 回归测试：DLX add_row 重复列去重，不破坏十字链表或输出重叠覆盖
    {
        DLX::init(4);
        DLX::add_row(1, {3, 1, 2, 1});
        DLX::add_row(2, {3, 4});
        DLX::add_row(3, {1, 2});
        DLX::add_row(4, {4});
        assert(DLX::dance());
        int cov = 0, row_mask[5] = {0, 0b0111, 0b1100, 0b0011, 0b1000};
        for (int r : DLX::ans) {
            assert((cov & row_mask[r]) == 0);
            cov |= row_mask[r];
        }
        assert(cov == 0b1111);
    }
}
