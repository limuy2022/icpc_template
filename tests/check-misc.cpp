#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/02-common/forward-star.cpp"
#include "templates/03-strings/string-hash.cpp"
#include "templates/03-strings/pam.cpp"
#include "templates/03-strings/min-representation.cpp"
#include "templates/15-data-structures/binary-trie.cpp"
#include "templates/06-geometry/point.cpp"
#include "templates/06-geometry/minimum-enclosing-circle.cpp"
#include "templates/06-geometry/half-plane-clip.cpp"
#include "templates/06-geometry/half-plane-inter.cpp"
#include "templates/06-geometry/circle-ops.cpp"
#include "templates/07-graphs/hld.cpp"
using HLD::build_hld;
using HLD::fa;
#include "templates/07-graphs/euler-path.cpp"
#include "templates/07-graphs/virtual-tree.cpp"
#include "templates/07-graphs/blossom.cpp"
using BL::blossom;
#include "templates/07-graphs/dmst.cpp"
#include "templates/07-graphs/kruskal-tree.cpp"
using KRT::build_kruskal_tree;
using KRT::KEdge;
#include "templates/11-fft/fft.cpp"
#include "templates/11-fft/ntt.cpp"
#include "templates/11-fft/fwt.cpp"
#include "templates/11-fft/mtt-poly-inv.cpp"
#include "templates/16-math-misc/lagrange.cpp"
#include "templates/16-math-misc/matrix-pow.cpp"
#include "templates/11-fft/berlekamp-massey.cpp"
#include "templates/16-math-misc/simpson.cpp"
#include "templates/16-math-misc/gauss-legendre.cpp"
#include "templates/16-math-misc/simplex.cpp"
#include "templates/18-random/random-utils.cpp"

int main() {
    mt19937 rng(1601);

    // 1. Strings: DoubleHash, PAM, min_representation, 01-Trie
    for (int tc = 0; tc < 120; ++tc) {
        int n = 1 + rng() % 25;
        string s(n, 'a');
        for (char& c : s) c += rng() % 3;
        DoubleHash dh(s);
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j <= n; ++j) {
                int len = j - i;
                int k = rng() % (n - len + 1);
                assert((dh.get(i, j) == dh.get(k, k + len)) ==
                       (s.substr(i, len) == s.substr(k, len)));
            }
        PAM::init();
        for (char c : s) PAM::extend(c);
        PAM::propagate();
        map<string, int> pal;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j <= n; ++j) {
                string t = s.substr(i, j - i), r = t;
                reverse(r.begin(), r.end());
                if (t == r) ++pal[t];
            }
        assert(PAM::sz - 2 == (int)pal.size());
        long long tot_pal = 0, ref_tot = 0;
        for (int u = 2; u < PAM::sz; ++u) tot_pal += PAM::cnt[u];
        for (auto& [k, v] : pal) ref_tot += v;
        assert(tot_pal == ref_tot);

        string best_rot = s;
        for (int i = 1; i < n; ++i) best_rot = min(best_rot, s.substr(i) + s.substr(0, i));
        int mr = min_representation(s);
        assert(s.substr(mr) + s.substr(0, mr) == best_rot);

        T01::init();
        vector<int> xs(1 + rng() % 20);
        for (int& x : xs) x = rng() % 100000, T01::insert(x);
        for (int q = 0; q < 10; ++q) {
            int y = rng() % 100000, best = 0;
            for (int x : xs) best = max(best, x ^ y);
            assert(T01::max_xor(y) == best);
        }
    }

    // 2. Geometry: O(n log n) half-plane intersection vs O(n^2) clip_left, and circle ops
    for (int tc = 0; tc < 80; ++tc) {
        vector<Point> box = {{-100, -100}, {100, -100}, {100, 100}, {-100, 100}};
        vector<HLine> hls;
        for (int i = 0; i < 4; ++i) hls.emplace_back(box[i], box[(i + 1) % 4]);
        auto poly = box;
        int k = 1 + rng() % 8;
        for (int i = 0; i < k; ++i) {
            Point a{ld(int(rng() % 41) - 20), ld(int(rng() % 41) - 20)};
            Point b{ld(int(rng() % 41) - 20), ld(int(rng() % 41) - 20)};
            if (sgn(norm2(a - b)) == 0) continue;
            hls.emplace_back(a, b);
            poly = clip_left(poly, a, b);
        }
        auto got = half_plane_intersection(hls);
        auto area2 = [](const vector<Point>& p) {
            ld s = 0;
            for (size_t i = 0; i < p.size(); ++i) s += cross(p[i], p[(i + 1) % p.size()]);
            return fabsl(s);
        };
        assert(fabsl(area2(got) - area2(poly)) < 1e-6L);
    }
    {
        Circle c1{{0, 0}, 5}, c2{{8, 0}, 5};
        auto cl = circle_line_inter(c1, {-10, 3}, {10, 3});
        assert(cl.size() == 2 && fabsl(cl[0].x + 4) < 1e-9L && fabsl(cl[1].x - 4) < 1e-9L);
        auto cc = circle_circle_inter(c1, c2);
        assert(cc.size() == 2 && fabsl(cc[0].x - 4) < 1e-9L && fabsl(fabsl(cc[0].y) - 3) < 1e-9L);
        auto tg = point_circle_tangents({10, 0}, c1);
        assert(tg.size() == 2);
        for (Point t : tg) {
            assert(fabsl(length(t - c1.o) - c1.r) < 1e-9L);
            assert(fabsl(dot(t - c1.o, t - Point{10, 0})) < 1e-9L);
        }
        // Regression tests for HPI & circle_ops edge cases
        auto poly_smv = half_plane_intersection({
            HLine({0, 0}, {1e-7L, 0}), HLine({1, 0}, {1, 1e-7L}),
            HLine({1, 1}, {1 - 1e-7L, 1}), HLine({0, 1}, {0, 1 - 1e-7L}),
        });
        assert(poly_smv.size() == 4);
        auto poly_sl = half_plane_intersection({
            HLine({0, 0}, {1e-5L, 0}), HLine({0, 0}, {1e-5L, 1e-7L}),
            HLine({10, 0}, {10, 1}), HLine({10, 10}, {0, 10}), HLine({0, 10}, {0, 0}),
        });
        ld sl_a = 0;
        for (size_t i = 0; i < poly_sl.size(); ++i)
            sl_a += cross(poly_sl[i], poly_sl[(i + 1) % poly_sl.size()]);
        assert(fabsl(fabsl(sl_a) * 0.5L - 99.5L) < 1e-6L);
        assert(half_plane_intersection({
                   HLine({0, 1}, {0, 0}), HLine({0, 0}, {1, -1}), HLine({0, 0}, {1, 0}),
                   HLine({1, 0}, {1, 1}), HLine({1, 1}, {0, 1}),
               }).size() == 4);
        assert(half_plane_intersection({
                   HLine({0, 1}, {0, 0}), HLine({0, 0}, {1, 0}),
                   HLine({0, 0}, {0, 1}), HLine({1, 0}, {0, 0}),
               }).size() == 1);
        assert(half_plane_intersection({
                   HLine({0, 1}, {0, 0}), HLine({0, 0}, {1, 0}),
                   HLine({1, 0}, {1, 1}), HLine({1, 0}, {0, 0}),
               }).size() == 2);
        assert(half_plane_intersection({HLine({0, 0}, {0, 0})}).empty());

        assert(circle_line_inter({{0, 0}, 1000}, {-10, 1000 + 1e-14L}, {10, 1000 + 1e-14L}).size() == 1);
        assert(circle_line_inter({{0, 0}, 1e-7L}, {-1, 5e-7L}, {1, 5e-7L}).empty());
        assert(point_circle_tangents({1, 0}, {{0, 0}, 0}).size() == 1);
        assert(point_circle_tangents({1000 - 1e-14L, 0}, {{0, 0}, 1000}).size() == 1);
    }

    // 3. Graphs: Euler path, Virtual Tree, Blossom, DMST, Kruskal tree
    for (int tc = 0; tc < 80; ++tc) {
        // Euler path (directed & undirected)
        int n = 2 + rng() % 6, m = 1 + rng() % 10;
        for (bool dir : {false, true}) {
            vector<pair<int, int>> es;
            int cur = 1 + rng() % n;
            for (int i = 0; i < m; ++i) {
                int nxt = 1 + rng() % n;
                es.push_back({cur, nxt});
                cur = nxt;
            }
            shuffle(es.begin(), es.end(), rng);
            static int path[GA + 1];
            assert(euler_path(n, es.data(), m, dir, path));
            multiset<pair<int, int>> want, got;
            for (auto [u, v] : es) want.insert(dir ? pair{u, v} : pair{min(u, v), max(u, v)});
            for (int i = 0; i < m; ++i) {
                int u = path[i], v = path[i + 1];
                got.insert(dir ? pair{u, v} : pair{min(u, v), max(u, v)});
            }
            assert(want == got);
        }

        // Virtual Tree
        int tn = 2 + rng() % 20;
        Graph tg(tn);
        for (int v = 2; v <= tn; ++v) tg.add_undirected(v, 1 + rng() % (v - 1));
        build_hld(tg, 1);
        vector<int> keys;
        for (int i = 0, k = 1 + rng() % tn; i < k; ++i) keys.push_back(1 + rng() % tn);
        auto [vnodes, vedges] = build_virtual_tree(keys);
        assert(vedges.size() + 1 == vnodes.size());
        set<int> vset(vnodes.begin(), vnodes.end());
        for (int x : keys) assert(vset.count(x));
        for (int x : keys)
            for (int y : keys) assert(vset.count(HLD::lca(x, y)));

        // Blossom vs exact bitmask DP on general graphs (n <= 10)
        int bn = 2 + rng() % 9;
        Graph bg(bn);
        vector<int> adj_mask(bn);
        for (int u = 0; u < bn; ++u)
            for (int v = u + 1; v < bn; ++v)
                if (rng() % 3 == 0) {
                    bg.add_undirected(u + 1, v + 1);
                    adj_mask[u] |= 1 << v;
                    adj_mask[v] |= 1 << u;
                }
        vector<int> dp(1 << bn, 0);
        for (int mask = 1; mask < (1 << bn); ++mask) {
            int u = __builtin_ctz(mask);
            dp[mask] = dp[mask ^ (1 << u)];
            for (int rem = mask & adj_mask[u]; rem; rem &= rem - 1) {
                int v = __builtin_ctz(rem);
                dp[mask] = max(dp[mask], 1 + dp[mask ^ (1 << u) ^ (1 << v)]);
            }
        }
        int got_m = blossom(bg);
        assert(got_m == dp[(1 << bn) - 1]);
        int paired = 0;
        for (int u = 1; u <= bn; ++u)
            if (BL::match[u]) {
                assert(BL::match[BL::match[u]] == u);
                assert(adj_mask[u - 1] >> (BL::match[u] - 1) & 1);
                ++paired;
            }
        assert(paired == 2 * got_m);

        // DMST vs brute spanning arborescence (n <= 5)
        int dn = 2 + rng() % 4;
        vector<DEdge> des;
        for (int u = 1; u <= dn; ++u)
            for (int v = 1; v <= dn; ++v)
                if (u != v && rng() % 2) des.push_back({u, v, 1 + (ll)(rng() % 20)});
        ll brute_dmst = LLONG_MAX;
        int em = (int)des.size();
        if (em <= 12) {
            for (int mask = 0; mask < (1 << em); ++mask) {
                if (__builtin_popcount(mask) != dn - 1) continue;
                int indeg[6]{}, reach = 1 << 1;
                ll cost = 0;
                bool ok = true;
                for (int i = 0; i < em; ++i)
                    if (mask >> i & 1) {
                        if (++indeg[des[i].v] > 1 || des[i].v == 1) ok = false;
                        cost += des[i].w;
                    }
                if (!ok) continue;
                for (int it = 0; it < dn; ++it)
                    for (int i = 0; i < em; ++i)
                        if ((mask >> i & 1) && (reach >> des[i].u & 1))
                            reach |= 1 << des[i].v;
                if (__builtin_popcount(reach) == dn) brute_dmst = min(brute_dmst, cost);
            }
            ll got_d;
            assert(dmst(dn, 1, des.data(), em, got_d) == (brute_dmst != LLONG_MAX));
            if (brute_dmst != LLONG_MAX) assert(got_d == brute_dmst);
            DEdge single[] = {{1, 2, -1}};
            assert(dmst(2, 1, single, 1, got_d) && got_d == -1);
        }

        // Kruskal reconstruction tree vs Floyd minimax path
        int kn = 2 + rng() % 8;
        vector<KEdge> kes;
        ll floyd[10][10];
        for (int i = 1; i <= kn; ++i)
            for (int j = 1; j <= kn; ++j) floyd[i][j] = (i == j ? 0 : LLONG_MAX / 4);
        for (int u = 1; u <= kn; ++u)
            for (int v = u + 1; v <= kn; ++v)
                if (rng() % 2) {
                    ll w = 1 + rng() % 30;
                    kes.push_back({u, v, w});
                    floyd[u][v] = floyd[v][u] = min(floyd[u][v], w);
                }
        for (int k = 1; k <= kn; ++k)
            for (int i = 1; i <= kn; ++i)
                for (int j = 1; j <= kn; ++j)
                    floyd[i][j] = min(floyd[i][j], max(floyd[i][k], floyd[k][j]));
        int tot = build_kruskal_tree(kn, kes.data(), kes.size());
        for (int u = 1; u <= kn; ++u)
            for (int v = u + 1; v <= kn; ++v) {
                if (floyd[u][v] >= LLONG_MAX / 4) continue;
                // Climb in Kruskal tree to find LCA
                vector<int> anc(tot + 1);
                for (int x = u; x; x = KRT::fa[x]) anc[x] = 1;
                int lca = v;
                while (!anc[lca]) lca = KRT::fa[lca];
                assert(KRT::val[lca] == floyd[u][v]);
            }
    }

    // 4. FWT, MTT, Poly Inverse
    for (int tc = 0; tc < 60; ++tc) {
        int n = 1 << (1 + rng() % 5);
        vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) a[i] = rng() % 1000, b[i] = rng() % 1000;
        for (int op = 0; op < 3; ++op) {
            vector<int> fa = a, fb = b, ref(n);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    int idx = op == 0 ? (i | j) : (op == 1 ? (i & j) : (i ^ j));
                    ref[idx] = (ref[idx] + 1LL * a[i] * b[j]) % FWT_MOD;
                }
            if (op == 0) fwt_or(fa, 1), fwt_or(fb, 1);
            else if (op == 1) fwt_and(fa, 1), fwt_and(fb, 1);
            else fwt_xor(fa, 1), fwt_xor(fb, 1);
            for (int i = 0; i < n; ++i) fa[i] = (int)(1LL * fa[i] * fb[i] % FWT_MOD);
            if (op == 0) fwt_or(fa, -1);
            else if (op == 1) fwt_and(fa, -1);
            else fwt_xor(fa, -1);
            assert(fa == ref);
        }
        int mod = (tc % 2 ? 1000000007 : 1000000000);
        vector<int> pa(1 + rng() % 15), pb(1 + rng() % 15);
        for (int& x : pa) x = rng() % mod;
        for (int& x : pb) x = rng() % mod;
        vector<int> pref(pa.size() + pb.size() - 1);
        for (size_t i = 0; i < pa.size(); ++i)
            for (size_t j = 0; j < pb.size(); ++j)
                pref[i + j] = (int)((pref[i + j] + 1LL * pa[i] * pb[j]) % mod);
        assert(convolution_mtt(pa, pb, mod) == pref);

        int m = 1 + rng() % 15;
        vector<int> f(m);
        for (int& x : f) x = rng() % NTT_MOD;
        f[0] = 1 + rng() % (NTT_MOD - 1);
        auto inv = poly_inv(f, m);
        auto prod = convolution_ntt(f, inv);
        assert(prod[0] == 1);
        for (int i = 1; i < m; ++i) assert(prod[i] == 0);
    }

    // 5. Lagrange, Matrix Pow, Berlekamp-Massey, Simpson, Simplex
    const ll P = 1000000007;
    for (int tc = 0; tc < 60; ++tc) {
        int d = rng() % 6;
        vector<ll> coef(d + 1);
        for (ll& c : coef) c = rng() % 100;
        auto eval = [&](ll x) {
            ll r = 0, pw = 1;
            for (ll c : coef) r = (r + c * pw) % P, pw = pw * norm(x, P) % P;
            return r;
        };
        vector<ll> xs(d + 1), ys(d + 1);
        for (int i = 0; i <= d; ++i) xs[i] = i, ys[i] = eval(i);
        ll q = rng() % 100000;
        assert(lagrange(xs, ys, q, P) == eval(q));
        assert(lagrange_consecutive(ys, q, P) == eval(q));
    }
    {
        Mat A(2, 2);
        A[0][0] = A[0][1] = A[1][0] = 1;
        auto R = mat_pow(A, 10, P);
        assert(R[0][0] == 89 && R[0][1] == 55);
    }
    {
        // Fibonacci & order-3 recurrence for BM
        vector<ll> fib = {1, 1, 2, 3, 5, 8, 13, 21};
        auto c = berlekamp_massey(fib, P);
        assert(c == (vector<ll>{1, 1}));
        vector<ll> s = {1, 2, 5};
        for (int i = 3; i < 16; ++i)
            s.push_back((3 * s[i - 1] + 2 * s[i - 2] + 7 * s[i - 3]) % P);
        auto c3 = berlekamp_massey(vector<ll>(s.begin(), s.begin() + 9), P);
        assert(c3.size() == 3);
        for (int i = 9; i < 16; ++i) {
            ll pred = 0;
            for (int j = 0; j < 3; ++j) pred = (pred + c3[j] * s[i - 1 - j]) % P;
            assert(pred == s[i]);
        }
    }
    {
        double pi_est = 4.0 * integrate([](double x) { return sqrt(1.0 - x * x); }, 0.0, 1.0, 1e-8);
        assert(fabs(pi_est - acos(-1.0)) < 1e-6);
        double sin_est = integrate([](double x) { return sin(x); }, 0.0, acos(-1.0), 1e-9);
        assert(fabs(sin_est - 2.0) < 1e-7);
    }
    {
        // max 3x + 2y s.t. x + y <= 4, 2x + y <= 5, x,y >= 0 -> optimal at (1, 3), val = 9
        double ans = 0;
        double x[2], rhs[] = {4, 5}, obj[] = {3, 2};
        static double mat[10][LP_N] = {{1, 1}, {2, 1}};
        int st = simplex(2, 2, mat, rhs, obj, ans, x);
        assert(st == 1 && fabs(ans - 9.0) < 1e-7 && fabs(x[0] - 1.0) < 1e-7 &&
               fabs(x[1] - 3.0) < 1e-7);
        // infeasible: x <= -1, x >= 0
        rhs[0] = -1;
        assert(simplex(1, 1, mat, rhs, obj, ans, x) == 0);
        // unbounded: max x s.t. -x <= 1, x >= 0
        mat[0][0] = -1;
        rhs[0] = 1;
        assert(simplex(1, 1, mat, rhs, obj, ans, x) == -1);

        // Randomized 2D bounded LP vs exact vertex enumeration (feasible & infeasible)
        for (int tc = 0; tc < 80; ++tc) {
            int m = 2 + rng() % 6;
            vector<vector<double>> A;
            vector<double> b;
            for (int i = 0; i < m; ++i) {
                double a0 = int(rng() % 11) - 5, a1 = int(rng() % 11) - 5;
                if (a0 == 0 && a1 == 0) a0 = 1;
                double bi = int(rng() % 21) - 5;
                A.push_back({a0, a1});
                b.push_back(bi);
            }
            // Add bounding box x0 <= 10, x1 <= 10 to ensure boundedness
            A.push_back({1, 0}), b.push_back(10);
            A.push_back({0, 1}), b.push_back(10);
            vector<double> c = {double(int(rng() % 11) - 5), double(int(rng() % 11) - 5)};
            // All boundary lines: A[i] . x = b[i], plus x0 = 0, x1 = 0
            vector<array<double, 3>> lines;
            for (size_t i = 0; i < A.size(); ++i) lines.push_back({A[i][0], A[i][1], b[i]});
            lines.push_back({1, 0, 0});
            lines.push_back({0, 1, 0});
            bool has_feas = false;
            double best = -1e18;
            for (size_t i = 0; i < lines.size(); ++i)
                for (size_t j = i + 1; j < lines.size(); ++j) {
                    double det = lines[i][0] * lines[j][1] - lines[i][1] * lines[j][0];
                    if (fabs(det) < 1e-12) continue;
                    double px = (lines[i][2] * lines[j][1] - lines[i][1] * lines[j][2]) / det;
                    double py = (lines[i][0] * lines[j][2] - lines[i][2] * lines[j][0]) / det;
                    if (px < -1e-9 || py < -1e-9) continue;
                    bool ok = true;
                    for (size_t k = 0; k < A.size(); ++k)
                        if (A[k][0] * px + A[k][1] * py > b[k] + 1e-9) ok = false;
                    if (ok) has_feas = true, best = max(best, c[0] * px + c[1] * py);
                }
            double got_ans = 0;
            double got_x[2];
            for (int i = 0; i < (int)A.size(); i++) copy_n(A[i].data(), 2, mat[i]);
            int status = simplex(A.size(), 2, mat, b.data(), c.data(), got_ans, got_x);
            assert((status == 1) == has_feas);
            if (has_feas) {
                assert(fabs(got_ans - best) < 1e-6);
                assert(got_x[0] >= -1e-7 && got_x[1] >= -1e-7);
                for (size_t k = 0; k < A.size(); ++k)
                    assert(A[k][0] * got_x[0] + A[k][1] * got_x[1] <= b[k] + 1e-6);
            }
        }
    }

    // 6. Random utilities sanity check
    {
        xs_state = 123456789ULL;
        set<uint64_t> seen;
        for (int i = 0; i < 200; ++i) {
            long long v = rand_int(-50, 50);
            assert(-50 <= v && v <= 50);
            double d = rand_real(-2.0, 3.0);
            assert(-2.0 <= d && d < 3.0);
            seen.insert(xorshift64());
        }
        assert(seen.size() == 200);
        assert(splitmix64(0) != splitmix64(1));
        assert(time_seed() > 0);
    }

    // 7. 回归测试：Blossom 嵌套花错解/死循环、DMST O(VE) 复杂度、MTT 大长高精度、
    //    BM/Lagrange 64 位素数与空输入、Simpson 最小深度、Simplex Bland/pivot/n=0
    {
        Graph bg10(10);
        for (auto [u, v] : vector<pair<int, int>>{{7, 3}, {10, 4}, {8, 6}, {5, 10}, {3, 4},
                                                  {2, 5}, {8, 9}, {1, 2}, {8, 2}, {7, 2},
                                                  {10, 3}, {7, 6}, {1, 5}})
            bg10.add_undirected(u, v);
        assert(blossom(bg10) == 5);
        Graph bg18(18);
        for (auto [u, v] : vector<pair<int, int>>{{13, 11}, {16, 2}, {6, 12}, {14, 4},
                                                  {17, 15}, {4, 9}, {3, 11}, {13, 18},
                                                  {12, 11}, {2, 18}, {10, 7}, {3, 10},
                                                  {8, 5}, {13, 5}, {17, 6}, {10, 1},
                                                  {9, 2}, {1, 16}, {1, 7}, {17, 2}, {12, 14}})
            bg18.add_undirected(u, v);
        assert(blossom(bg18) == 9);

        // DMST 稀疏链 + 嵌套缩环：修复后 O(VE) 毫秒级，旧版 O(V^3) 慢百倍以上
        {
            int V = 2001;
            vector<DEdge> des;
            for (int i = 2; i <= 1301; ++i) des.push_back({i - 1, i, 1});
            for (int k = 0; k < 700; ++k) {
                int x = 1302 + k;
                des.push_back({x - 1, x, 1000000 - k});
                des.push_back({x, x - 1, 1});
            }
            ll out = 0;
            auto t0 = chrono::steady_clock::now();
            assert(dmst(V, 1, des.data(), (int)des.size(), out) && out == 699756650LL);
            auto ms = chrono::duration_cast<chrono::milliseconds>(
                          chrono::steady_clock::now() - t0)
                          .count();
            assert(ms < 400);
        }

        // MTT 大长度高精度验证（len=300000, mod=10^9+7）
        {
            int len = 300000, mod = 1000000007, v = 999981055;
            vector<int> a(len, v), b(len, v);
            auto res = convolution_mtt(a, b, mod);
            ll v2 = 1LL * v * v % mod;
            assert((int)res.size() == 2 * len - 1);
            for (int k = 0; k < 2 * len - 1; ++k) {
                int cnt = k < len ? k + 1 : 2 * len - 1 - k;
                assert(res[k] == (int)(cnt * v2 % mod));
            }
        }

        // Berlekamp-Massey 与 Lagrange 64 位素数及空输入
        {
            ll p64 = 1000000000039LL;
            vector<ll> c = {123456789012LL, 987654321098LL};
            vector<ll> s = {111111111111LL, 222222222222LL};
            for (int i = 2; i < 6; ++i)
                s.push_back(norm((i128)c[0] * s[i - 1] + (i128)c[1] * s[i - 2], p64));
            assert(berlekamp_massey(s, p64) == c);
            vector<ll> bigs = {1000000000001LL, 2000000000003LL, 3000000000004LL,
                               5000000000007LL};
            assert((berlekamp_massey(bigs, 998244353LL) == vector<ll>{1, 1}));
            assert(lagrange_consecutive({5, 9, 15}, 1000000007LL, p64) == 16961000075LL);
            assert(lagrange_consecutive({}, 5, 998244353LL) == 0);
            assert(lagrange({-1, 0}, {1, 2}, LLONG_MAX, 998244353LL) ==
                   norm((i128)LLONG_MAX + 2, 998244353LL));
            ll p63 = 9223372036854775783LL;
            assert(lagrange({0, 1}, {1, (p63 - 1) / 2}, 2, p63) == p63 - 2);
            assert(min_representation(string("\x80" "a")) == 1);
            int ep[2] = {-1, -1};
            assert(!euler_path(0, nullptr, 0, false, ep) && ep[0] == -1);
        }

        // Simpson 最小递归深度、复用端中点次数、尖点与换元消奇点验证
        {
            double pi = acos(-1.0);
            double r1 = integrate([pi](double x) { return 1.0 - cos(8.0 * pi * x); }, 0.0,
                                  1.0, 1e-8);
            assert(fabs(r1 - 1.0) < 1e-6);
            double r2 = integrate(
                [](double x) {
                    double t = (x - 0.12) / 0.01;
                    return exp(-t * t);
                },
                0.0, 1.0, 1e-8);
            assert(fabs(r2 - 0.01 * sqrt(pi)) < 1e-6);
            // 3 次多项式仅强制细分 4 层（16 段），透传复用仅需 3 + 2*(1+2+4+8+16) = 65 次求值
            int evals = 0;
            double r3 = integrate(
                [&](double x) {
                    ++evals;
                    return 4.0 * x * x * x - 3.0 * x * x + 2.0 * x - 1.0;
                },
                0.0, 2.0, 1e-10);
            assert(fabs(r3 - 10.0) < 1e-12 && evals == 65);
            // 退化空区间与折线尖点 |x - 0.3|
            assert(fabs(integrate([](double x) { return x * x; }, 1.5, 1.5, 1e-8)) < 1e-12);
            double r4 = integrate([](double x) { return fabs(x - 0.3); }, 0.0, 1.0, 1e-8);
            assert(fabs(r4 - 0.29) < 1e-6);
            // x = t^2 消除 \int_0^1 x^{-1/2} dx 奇点，验证换元精确性
            double r5 = integrate([](double t) { return 2.0 * cos(t * t); }, 0.0, 1.0, 1e-9);
            double ref5 = 0.0, term = 2.0; // 2 * sum (-1)^k / ((4k+1)*(2k)!)
            for (int k = 0; k < 12; ++k) {
                if (k > 0) term = -term / ((2 * k - 1) * (2 * k));
                ref5 += term / (4 * k + 1);
            }
            assert(fabs(r5 - ref5) < 1e-8);
        }

        // Gauss-Legendre：2n-1 次多项式精确性、超高精度、开型不踩端点、复合分段与 2D/3D 重积分
        {
            const long double pi = acosl(-1.0L), e1 = expl(1.0L);
            // 1. 随机多项式验证代数精度 2n - 1（含 n = 1 与奇偶点数切换）
            for (int n : {1, 2, 3, 5, 8, 16}) {
                GL::init(n);
                int deg = 2 * n - 1;
                vector<long double> c(deg + 1);
                for (int k = 0; k <= deg; ++k)
                    c[k] = ((int)(rng() % 2001) - 1000) / 500.0L;
                long double l = -1.3L + (rng() % 100) / 100.0L;
                long double r = l + 0.5L + (rng() % 200) / 100.0L;
                auto eval_p = [&](long double x) {
                    long double res = 0;
                    for (int k = deg; k >= 0; --k) res = res * x + c[k];
                    return res;
                };
                auto eval_antideriv = [&](long double x) {
                    long double res = 0, pw = x;
                    for (int k = 0; k <= deg; ++k) {
                        res += c[k] * pw / (k + 1);
                        pw *= x;
                    }
                    return res;
                };
                long double got = GL::query(eval_p, l, r);
                long double ref = eval_antideriv(r) - eval_antideriv(l);
                assert(fabsl(got - ref) < 1e-12L * (1.0L + fabsl(ref)));
                // 反向与空区间
                assert(fabsl(GL::query(eval_p, r, l) + got) < 1e-12L * (1.0L + fabsl(ref)));
                assert(fabsl(GL::query(eval_p, l, l)) < 1e-18L);
            }
            // 2. 光滑函数超高精度与开型端点不炸 NaN（sin(x)/x 在 x=0 未特判）
            GL::init(24);
            assert(fabsl(GL::query([](long double x) { return 4.0L / (1.0L + x * x); },
                                   0.0L, 1.0L) - pi) < 1e-16L);
            long double si = GL::query([](long double x) { return sinl(x) / x; }, 0.0L, 1.0L);
            long double si_ref = 0.0L, fac = 1.0L;
            for (int k = 0; k < 12; ++k) {
                if (k > 0) fac *= -(2 * k) * (2 * k + 1);
                si_ref += 1.0L / ((2 * k + 1) * fac);
            }
            assert(fabsl(si - si_ref) < 1e-16L);
            // 3. 复合分段处理多周期振荡函数
            GL::init(16);
            long double osc = GL::integrate(
                [](long double x) {
                    long double s = sinl(x);
                    return s * s;
                },
                0.0L, 20.0L * pi, 20);
            assert(fabsl(osc - 10.0L * pi) < 1e-14L);
            // 4. 二维/三维变限重积分嵌套
            long double i2 = GL::query(
                [](long double x) {
                    return GL::query([x](long double y) { return expl(x + y); }, 0.0L, 1.0L - x);
                },
                0.0L, 1.0L);
            assert(fabsl(i2 - 1.0L) < 1e-16L);
            long double i3 = GL::query(
                [](long double x) {
                    return GL::query(
                        [x](long double y) {
                            return GL::query(
                                [x, y](long double z) { return expl(x + y + z); }, 0.0L,
                                1.0L - x - y);
                        },
                        0.0L, 1.0L - x);
                },
                0.0L, 1.0L);
            assert(fabsl(i3 - (0.5L * e1 - 1.0L)) < 1e-16L);
            // 5. 自适应 Gauss-Legendre：未知尖点、端点 sqrt 奇点、窄高斯峰与周期函数
            GL::init(8);
            long double a1 = GL::adaptive([](long double x) { return fabsl(x - 0.371L); },
                                          0.0L, 1.0L, 1e-12L);
            assert(fabsl(a1 - 0.266641L) < 1e-11L);
            long double a2 = 4.0L * GL::adaptive(
                [](long double x) { return sqrtl(max(0.0L, 1.0L - x * x)); }, 0.0L, 1.0L,
                1e-12L);
            assert(fabsl(a2 - pi) < 1e-10L);
            long double a3 = GL::adaptive(
                [pi](long double x) { return 1.0L - cosl(8.0L * pi * x); }, 0.0L, 1.0L,
                1e-12L);
            assert(fabsl(a3 - 1.0L) < 1e-11L);
            long double a4 = GL::adaptive(
                [](long double x) {
                    long double t = (x - 0.12L) / 0.01L;
                    return expl(-t * t);
                },
                0.0L, 1.0L, 1e-12L);
            assert(fabsl(a4 - 0.01L * sqrtl(pi)) < 1e-11L);
        }

        // Simplex：Beale 退化 LP 不死循环、小系数 pivot 不丢项、n=0 不越界
        {
            static double mat[10][LP_N];
            double ans = 0, x[4];
            double A1[3][4] = {
                {0.25, -8, -1, 9}, {0.5, -12, -0.5, 3}, {0, 0, 1, 0}};
            double b1[3] = {0, 0, 1}, c1[4] = {0.75, -20, 0.5, -6};
            for (int i = 0; i < 3; ++i) copy_n(A1[i], 4, mat[i]);
            assert(simplex(3, 4, mat, b1, c1, ans, x) == 1 && fabs(ans - 1.25) < 1e-7 &&
                   fabs(x[0] - 1.0) < 1e-7 && fabs(x[2] - 1.0) < 1e-7);

            double A2[3][2] = {{1e-7, -1000}, {8e-10, 0}, {0, 1}};
            double b2[3] = {1e-7, 8e-4, 1}, c2[2] = {10, 1};
            for (int i = 0; i < 3; ++i) copy_n(A2[i], 2, mat[i]);
            assert(simplex(3, 2, mat, b2, c2, ans, x) == 1 &&
                   fabs(ans - 10000001.0) < 1e-2 && fabs(x[0] - 1e6) < 1e-2);

            double b3[1] = {5}, c3[1] = {0};
            assert(simplex(1, 0, mat, b3, c3, ans, x) == 1 && fabs(ans) < 1e-9);
        }
    }
}
