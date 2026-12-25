#include <cassert>
#include "templates/19-heuristic-opt/timer-sa.cpp"
#include "templates/19-heuristic-opt/beam-search.cpp"
#include "templates/19-heuristic-opt/lns-ops.cpp"
#include "templates/19-heuristic-opt/sets-grid.cpp"

// Regression tests for P1-43, P1-44
static void reg_grid2d_boundary() {
    {
        Grid2D g(20, 20, 0.1);
        g.add(0, 0.3, 0.0);
        g.add(1, 0.0, 0.3);
        int found_x = 0, found_y = 0;
        g.near(0.5, 0.0, 0.2, [&](int id) {
            if (id == 0 && hypot(0.3 - 0.5, 0.0) <= 0.2 + 1e-12) ++found_x;
        });
        g.near(0.0, 0.5, 0.2, [&](int id) {
            if (id == 1 && hypot(0.0, 0.3 - 0.5) <= 0.2 + 1e-12) ++found_y;
        });
        assert(found_x == 1 && found_y == 1);
    }
    {
        Grid2D g(10, 10, 1.0);
        double px = nextafter(1.0, 0.0);
        assert(hypot(2.0 - px, 0.0) <= 1.0);
        g.add(0, px, 0.0);
        int found = 0;
        g.near(2.0, 0.0, 1.0, [&](int id) {
            if (id == 0 && hypot(2.0 - px, 0.0) <= 1.0) ++found;
        });
        assert(found == 1);
        assert(g.gx(-1e12) == 0 && g.gy(1e12) == 9);
    }
}

static void reg_indexed_set_sample() {
    mt19937 rng(1944);
    IndexedSet iset(20);
    for (int x : {3, 7, 11, 19}) iset.insert(x);
    for (int i = 0; i < 40; ++i) {
        int a = iset.sample(rng);
        int b = iset.sample(rng());
        uint64_t r = rng();
        int c = iset.sample(r);
        assert(iset.has(a) && iset.has(b) && iset.has(c));
    }
}

int main() {
    mt19937 rng(1901);

    // 1. Time-based SA on a circle TSP (optimal tour length = n * chord_len)
    {
        int n = 16;
        double pi = acos(-1.0);
        vector<pair<double, double>> pts(n);
        for (int i = 0; i < n; ++i)
            pts[i] = {cos(2 * pi * i / n), sin(2 * pi * i / n)};
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        double dist[16][16];
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                dist[i][j] = hypot(pts[perm[i]].first - pts[perm[j]].first,
                                   pts[perm[i]].second - pts[perm[j]].second);
        double opt = n * hypot(pts[0].first - pts[1].first, pts[0].second - pts[1].second);
        auto [got, tour] = SA::tsp(dist, n, 30.0, 2.0, 1e-4);
        assert((int)tour.size() == n && got <= opt * 1.05);
    }

    // 2. Beam Search on a multi-stage grid DP (exact optimal when width >= states)
    {
        int steps = 8, states = 5;
        vector<vector<int>> val(steps, vector<int>(states));
        for (auto& row : val)
            for (int& x : row) x = 1 + rng() % 50;
        vector<long long> dp(states, LLONG_MIN / 4);
        dp[0] = 0;
        for (int t = 0; t < steps; ++t) {
            vector<long long> ndp(states, LLONG_MIN / 4);
            for (int s = 0; s < states; ++s)
                for (int d : {-1, 0, 1}) {
                    int ns = s + d;
                    if (0 <= ns && ns < states) ndp[ns] = max(ndp[ns], dp[s] + val[t][ns]);
                }
            dp.swap(ndp);
        }
        long long exact = *max_element(dp.begin(), dp.end());
        auto [got, ops] = beam_search(
            BeamNode{0, 0, 0, 0}, steps, 16,
            [&](const BeamNode& u, auto push) {
                int t = u.state / states, s = u.state % states;
                for (int d : {-1, 0, 1}) {
                    int ns = s + d;
                    if (0 <= ns && ns < states) {
                        int nxt_st = (t + 1) * states + ns;
                        push(u.score + val[t][ns], (uint64_t)nxt_st, d, nxt_st);
                    }
                }
            });
        assert(got == exact && (int)ops.size() == steps);
    }

    // 3. LNS route operators + lns_optimize
    {
        vector<int> p = {0, 1, 2, 3, 4, 5};
        op_2opt(p, 1, 4);
        assert((p == vector<int>{0, 4, 3, 2, 1, 5}));
        op_relocate(p, 1, 4);
        assert((p == vector<int>{0, 3, 2, 1, 4, 5}));
        op_swap(p, 0, 5);
        assert((p == vector<int>{5, 3, 2, 1, 4, 0}));
        op_or_opt(p, 1, 2, 3);
        assert((p == vector<int>{5, 1, 4, 3, 2, 0}));
        auto best = lns_optimize(
            vector<int>{0, 0, 0, 0, 0}, 2, 5.0,
            [](vector<int>& s, int k, mt19937& r) {
                for (int i = 0; i < k; ++i) s[r() % s.size()] = 0;
            },
            [](vector<int>& s) {
                for (int& x : s)
                    if (!x) x = 1;
            },
            [](const vector<int>& s) { return accumulate(s.begin(), s.end(), 0LL); });
        assert(accumulate(best.begin(), best.end(), 0) == 5);
    }

    // 4. FastSet vs std::set & Grid2D vs brute-force radius query
    {
        FastSet fs(50);
        IndexedSet iset(50);
        for (int round = 0; round < 30; ++round) {
            fs.clear(), iset.clear();
            set<int> ref, iref;
            for (int i = 0; i < 40; ++i) {
                int x = rng() % 50;
                assert(fs.insert(x) == ref.insert(x).second);
                if (rng() % 3)
                    assert(iset.insert(x) == iref.insert(x).second);
                else
                    assert(iset.erase(x) == (iref.erase(x) > 0));
                if (!iref.empty()) assert(iref.count(iset.sample(rng())));
            }
            for (int x = 0; x < 50; ++x) {
                assert(fs.has(x) == bool(ref.count(x)));
                assert(iset.has(x) == bool(iref.count(x)));
            }
            vector<int> got_e = iset.elems;
            sort(got_e.begin(), got_e.end());
            assert(got_e == vector<int>(iref.begin(), iref.end()));
        }
        Grid2D g(20, 20, 5.0);
        vector<pair<double, double>> pts(100);
        for (int i = 0; i < 100; ++i) {
            pts[i] = {double(rng() % 1000) / 10.0, double(rng() % 1000) / 10.0};
            g.add(i, pts[i].first, pts[i].second);
        }
        for (int q = 0; q < 20; ++q) {
            double qx = double(rng() % 1000) / 10.0, qy = double(rng() % 1000) / 10.0;
            double R = 12.0;
            vector<int> got, ref;
            g.near(qx, qy, R, [&](int id) {
                if (hypot(pts[id].first - qx, pts[id].second - qy) <= R + 1e-9)
                    got.push_back(id);
            });
            for (int i = 0; i < 100; ++i)
                if (hypot(pts[i].first - qx, pts[i].second - qy) <= R + 1e-9)
                    ref.push_back(i);
            sort(got.begin(), got.end());
            assert(got == ref);
        }
    }
    reg_grid2d_boundary();
    reg_indexed_set_sample();
}
