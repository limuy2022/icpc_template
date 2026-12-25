#include <cassert>
#include <chrono>
#include "templates/02-common/forward-star.cpp"
#include "templates/15-data-structures/dsu-rollback.cpp"
#include "templates/17-offline-misc/cdq-divide.cpp"
#include "templates/17-offline-misc/parallel-binsearch.cpp"
#include "templates/17-offline-misc/seg-divide.cpp"
#include "templates/17-offline-misc/mo-mod-rollback.cpp"
#include "templates/17-offline-misc/mo-tree.cpp"
#include "templates/15-data-structures/odt.cpp"
#include "templates/16-math-misc/fractional-programming.cpp"
#include "templates/19-heuristic-opt/fermat-sa.cpp"
#include "templates/17-offline-misc/misc-basic.cpp"
#include "templates/17-offline-misc/misc-expr-gw.cpp"

// Regression tests for P0-18, P0-27, P0-28, P1-42
static void reg_odt_split_bounds() {
    ODT::init({0, 10, 20, 30});
    ODT::assign(1, 3, 5);
    assert(ODT::s.size() == 1);
    assert(ODT::s.begin()->l == 1 && ODT::s.begin()->r == 3 && ODT::s.begin()->v == 5);
    ODT::init({0, 10, 20});
    assert(ODT::split(0) == ODT::s.end());
    assert(ODT::split(3) == ODT::s.end());
    ODT::init({0});
    assert(ODT::split(1) == ODT::s.end());
    ODT::assign(1, 1, 5);
    assert(ODT::s.size() == 1 && ODT::kth(1, 1, 1) == 5);
    ODT::init({0, 10, 20, 30});
    assert(ODT::kth(1, 3, 0) == -1 && ODT::kth(1, 3, -5) == -1);
}

static void reg_eval_expr_unary() {
    assert(eval_expr("-(1+2)") == -3);
    assert(eval_expr("2 * -(3+4)") == -14);
    assert(eval_expr("- 5") == -5);
    assert(eval_expr("--5") == 5);
    assert(eval_expr("2 * +5") == 10);
    assert(eval_expr("+( - ( 1 + 2 ) )") == -3);
    assert(eval_expr("-9223372036854775808") == LLONG_MIN);
    assert(eval_expr("(-9223372036854775808) + 1") == LLONG_MIN + 1);
}

static void reg_seg_divide_bounds() {
    SD::init(3, 0);
    SD::solve();
    SD::init(3, 3);
    SD::add(1, 1, 3, 0, 0, {1, 2});
    SD::add(1, 1, 3, 5, 6, {1, 2});
    SD::add(1, 1, 3, 3, 1, {1, 2});
    SD::solve();
    for (int t = 1; t <= 3; ++t) assert(SD::ans[t] == 3);
}

static void reg_mo_rollback_speed() {
    constexpr int T = 2000, n = 40, q = 40, V = 200000;
    const int vals[5] = {1, 50000, 100000, 150000, V};
    mt19937 r(1742);
    vector<int> a(n + 1);
    vector<array<int, 3>> qs(q);
    auto t0 = chrono::steady_clock::now();
    for (int tc = 0; tc < T; ++tc) {
        for (int i = 1; i <= n; ++i) a[i] = vals[r() % 5];
        for (int i = 0; i < q; ++i) {
            int l = 1 + int(r() % n), rr = 1 + int(r() % n);
            if (l > rr) swap(l, rr);
            qs[i] = {l, rr, i};
        }
        auto got = mo_rollback_mode(a, qs, V);
        if (tc < 20) {
            for (auto [l, rr, id] : qs) {
                int c[5] = {}, mx = 0;
                for (int i = l; i <= rr; ++i)
                    for (int k = 0; k < 5; ++k)
                        if (a[i] == vals[k]) mx = max(mx, ++c[k]);
                assert(got[id] == mx);
            }
        }
    }
    auto ms = chrono::duration_cast<chrono::milliseconds>(
                  chrono::steady_clock::now() - t0)
                  .count();
    assert(ms < 500);
}

int main() {
    mt19937 rng(1701);
    // 1. CDQ 3D partial order
    for (int tc = 0; tc < 50; tc++) {
        int n = rng() % 41;
        vector<array<int, 3>> pts(n);
        for (auto& p : pts) p = {1 + int(rng() % 8), 1 + int(rng() % 8), 1 + int(rng() % 8)};
        int got[41];
        cdq_3d(pts.data(), n, 10, got);
        for (int i = 0; i < n; ++i) {
            int exp = 0;
            for (int j = 0; j < n; ++j)
                if (i != j && pts[j][0] <= pts[i][0] && pts[j][1] <= pts[i][1] &&
                    pts[j][2] <= pts[i][2])
                    ++exp;
            assert(got[i] == exp);
        }
    }
    // 2. Parallel Binary Search
    {
        int n = 20;
        vector<int> a(n + 1);
        vector<PBOp> ops;
        for (int i = 1; i <= n; ++i) {
            a[i] = 1 + rng() % 15;
            ops.push_back({0, i, a[i], 1, 0});
        }
        vector<int> exp;
        for (int q = 0; q < 20; ++q) {
            if (q % 3 == 0) {
                int p = 1 + rng() % n, nv = 1 + rng() % 15;
                ops.push_back({0, p, a[p], -1, 0});
                a[p] = nv;
                ops.push_back({0, p, a[p], 1, 0});
            }
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            int k = 1 + rng() % (r - l + 1);
            ops.push_back({1, l, r, k, (int)exp.size()});
            vector<int> seg(a.begin() + l, a.begin() + r + 1);
            sort(seg.begin(), seg.end());
            exp.push_back(seg[k - 1]);
        }
        assert(parallel_binsearch(n, (int)exp.size(), 1, 15, ops) == exp);
    }
    // 3. SegDivide (randomized multi-test vs brute DSU at each timestamp)
    for (int tc = 0; tc < 15; ++tc) {
        int n = 2 + rng() % 10, T = 2 + rng() % 15;
        SD::init(n, T);
        vector<tuple<int, int, int, int>> evs;
        int m = 1 + rng() % 20;
        for (int i = 0; i < m; ++i) {
            int l = 1 + rng() % T, r = 1 + rng() % T;
            if (l > r) swap(l, r);
            int u = 1 + rng() % n, v = 1 + rng() % n;
            evs.push_back({l, r, u, v});
            SD::add(1, 1, T, l, r, {u, v});
        }
        SD::solve();
        for (int t = 1; t <= T; ++t) {
            vector<int> fa(n + 1);
            iota(fa.begin(), fa.end(), 0);
            function<int(int)> f = [&](int x) { return fa[x] == x ? x : fa[x] = f(fa[x]); };
            int comps = n;
            for (auto [l, r, u, v] : evs)
                if (l <= t && t <= r && f(u) != f(v)) fa[f(u)] = f(v), --comps;
            assert(SD::ans[t] == comps);
        }
    }
    // 4. Mo variants (modifiable, rollback, tree) randomized vs brute
    for (int tc = 0; tc < 15; ++tc) {
        int n = 5 + rng() % 20, V = 1 + rng() % 12;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = 1 + rng() % V;
        // Modifiable Mo
        vector<pair<int, int>> mods;
        vector<ModMoQuery> mqs;
        vector<int> cur = a, exp_m;
        for (int op = 0; op < 25; ++op) {
            if (rng() % 3 == 0) {
                int p = 1 + rng() % n, nv = 1 + rng() % V;
                mods.push_back({p, nv});
                cur[p] = nv;
            } else {
                int l = 1 + rng() % n, r = 1 + rng() % n;
                if (l > r) swap(l, r);
                mqs.push_back({l, r, (int)mods.size(), (int)exp_m.size()});
                set<int> s(cur.begin() + l, cur.begin() + r + 1);
                exp_m.push_back((int)s.size());
            }
        }
        if (!mqs.empty()) assert(mo_modifiable(a, mqs, mods, V) == exp_m);
        // Rollback Mo (mode frequency)
        vector<array<int, 3>> rqs;
        vector<int> exp_r;
        for (int q = 0; q < 20; ++q) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            rqs.push_back({l, r, q});
            vector<int> cnt(V + 1, 0);
            int mx = 0;
            for (int i = l; i <= r; ++i) mx = max(mx, ++cnt[a[i]]);
            exp_r.push_back(mx);
        }
        assert(mo_rollback_mode(a, rqs, V) == exp_r);
        // Tree Mo (distinct colors on tree path)
        vector<vector<int>> adj(n + 1);
        for (int i = 2; i <= n; ++i) {
            int p = 1 + rng() % (i - 1);
            adj[p].push_back(i), adj[i].push_back(p);
        }
        vector<pair<int, int>> tqs;
        vector<int> exp_t;
        for (int q = 0; q < 20; ++q) {
            int u = 1 + rng() % n, v = 1 + rng() % n;
            tqs.push_back({u, v});
            // BFS path from u to v
            vector<int> par(n + 1, -1);
            queue<int> que;
            que.push(u), par[u] = 0;
            while (!que.empty()) {
                int x = que.front();
                que.pop();
                for (int y : adj[x])
                    if (par[y] == -1) par[y] = x, que.push(y);
            }
            set<int> s;
            for (int x = v; x != 0; x = par[x]) s.insert(a[x]);
            exp_t.push_back((int)s.size());
        }
        static MoTree tree;
        tree.init(n);
        for (int i = 1; i <= n; i++)
            for (int v : adj[i]) tree.add(i, v);
        assert(mo_tree_distinct(tree, a, tqs, V) == exp_t);
    }
    // 5. ODT (randomized assign/add/kth vs brute array)
    {
        int n = 30;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = int(rng() % 21) - 10;
        ODT::init(a);
        for (int op = 0; op < 200; ++op) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            int tp = rng() % 3;
            if (tp == 0) {
                long long v = int(rng() % 21) - 10;
                ODT::assign(l, r, v);
                for (int i = l; i <= r; ++i) a[i] = v;
            } else if (tp == 1) {
                long long v = int(rng() % 11) - 5;
                ODT::add(l, r, v);
                for (int i = l; i <= r; ++i) a[i] += v;
            } else {
                int k = 1 + rng() % (r - l + 1);
                vector<long long> seg(a.begin() + l, a.begin() + r + 1);
                sort(seg.begin(), seg.end());
                assert(ODT::kth(l, r, k) == seg[k - 1]);
            }
        }
    }
    // 6. Frac programming & SA
    {
        double r = frac_programming_k({10, 4, 1}, {5, 1, 1}, 2);
        assert(fabs(r - 2.5) < 1e-6);
        assert(fabs(frac_programming_k({-1, -2}, {1, 1}, 1) - (-1.0)) < 1e-6);
        assert(fabs(frac_programming_k({1e12, 2e12}, {1, 1}, 1) - 2e12) < 1e4);
        assert(fabs(frac_programming_k({1e-6, 2e-6}, {1, 1}, 1) - 2e-6) < 1e-12);
        auto [fx, fy] = simulated_annealing_fermat({{0, 0, 1}, {2, 0, 1}, {1, 0, 1}});
        assert(fabs(fx - 1.0) < 1e-2 && fabs(fy) < 1e-2);
    }
    // 7. Misc algos (randomized maximal rectangle, Garsia-Wachs vs O(n^3) interval DP, eval_expr)
    {
        for (int tc = 0; tc < 30; ++tc) {
            int R = 1 + rng() % 8, C = 1 + rng() % 8;
            vector<vector<int>> g(R, vector<int>(C));
            for (int i = 0; i < R; ++i)
                for (int j = 0; j < C; ++j) g[i][j] = (tc == 0 ? 0 : (tc == 1 ? 1 : int(rng() % 2)));
            int best = 0;
            for (int r1 = 0; r1 < R; ++r1)
                for (int r2 = r1; r2 < R; ++r2)
                    for (int c1 = 0; c1 < C; ++c1)
                        for (int c2 = c1; c2 < C; ++c2) {
                            bool ok = true;
                            for (int i = r1; i <= r2 && ok; ++i)
                                for (int j = c1; j <= c2 && ok; ++j)
                                    if (!g[i][j]) ok = false;
                            if (ok) best = max(best, (r2 - r1 + 1) * (c2 - c1 + 1));
                        }
            int grid[16][16];
            assert(R <= 16 && C <= 16);
            for (int i = 0; i < R; i++) copy_n(g[i].data(), C, grid[i]);
            assert(maximal_rectangle(grid, R, C) == best);
        }
        assert(josephus(7, 3) == 3 && josephus(5, 2) == 2);
        for (int n = 1; n <= 30; ++n)
            for (int k = 1; k <= 15; ++k) {
                int j = 0;
                for (int i = 2; i <= n; ++i) j = (j + k) % i;
                assert(josephus(n, k) == j);
            }
        assert(majority_element({2, 1, 2, 3, 2}) == make_pair(true, 2));
        assert(!majority_element({1, 2, 3}).first);
        assert(fabs(kahan_sum({1e16, 1.0, -1e16, 2.0}) - 3.0) < 1e-9);
        assert(eval_expr("3 + 5 * (2 - 8) / 3") == -7);
        // Randomized expression trees vs eval_expr
        function<pair<string, long long>(int)> gen_expr = [&](int dep) -> pair<string, long long> {
            if (dep == 0 || rng() % 3 == 0) {
                long long v = int(rng() % 21) - 10;
                return {to_string(v), v};
            }
            auto [s1, v1] = gen_expr(dep - 1);
            auto [s2, v2] = gen_expr(dep - 1);
            int op = rng() % 4;
            if (op == 3 && v2 == 0) op = 0;
            if (op == 0) return {"(" + s1 + " + " + s2 + ")", v1 + v2};
            if (op == 1) return {"(" + s1 + " - " + s2 + ")", v1 - v2};
            if (op == 2 && llabs(v1) <= 1000 && llabs(v2) <= 1000)
                return {"(" + s1 + " * " + s2 + ")", v1 * v2};
            if (op == 3) return {"(" + s1 + " / " + s2 + ")", v1 / v2};
            return {"(" + s1 + " + " + s2 + ")", v1 + v2};
        };
        for (int tc = 0; tc < 80; ++tc) {
            auto [expr, val] = gen_expr(4);
            assert(eval_expr(expr) == val);
        }
        // Garsia-Wachs vs O(n^3) interval DP (optimal stone merging)
        for (int tc = 0; tc < 40; ++tc) {
            int n = 1 + rng() % 14;
            vector<long long> w(n), pre(n + 1, 0);
            for (int i = 0; i < n; ++i) w[i] = 1 + rng() % 30, pre[i + 1] = pre[i] + w[i];
            vector<vector<long long>> dp(n, vector<long long>(n, 0));
            for (int len = 2; len <= n; ++len)
                for (int l = 0; l + len - 1 < n; ++l) {
                    int r = l + len - 1;
                    dp[l][r] = LLONG_MAX;
                    for (int m = l; m < r; ++m)
                        dp[l][r] = min(dp[l][r], dp[l][m] + dp[m + 1][r] + pre[r + 1] - pre[l]);
                }
            assert(garsia_wachs(w) == dp[0][n - 1]);
        }
    }
    reg_odt_split_bounds();
    reg_eval_expr_unary();
    reg_seg_divide_bounds();
    reg_mo_rollback_speed();
}
