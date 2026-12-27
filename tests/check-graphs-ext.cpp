#include <cassert>
#include "templates/02-common/forward-star.cpp"
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/07-graphs/shortest-path.cpp"
#include "templates/07-graphs/tree-diam-lca.cpp"
#include "templates/07-graphs/kth-path.cpp"
#include "templates/07-graphs/centroid-decomp.cpp"
using CD::centroid_decomp_pairs;
#include "templates/07-graphs/steiner-tree.cpp"
#include "templates/07-graphs/bounded-flow.cpp"
#include "templates/07-graphs/stoer-wagner.cpp"
#include "templates/07-graphs/gomory-hu.cpp"
#include "templates/07-graphs/stable-match.cpp"
#include "templates/07-graphs/dominator-tree.cpp"
#include "templates/07-graphs/cycle-counting.cpp"
#include "templates/07-graphs/chordal-clique.cpp"
#include "templates/07-graphs/lgv-lemma.cpp"

int main() {
    mt19937 rng(7001);

    static SP::WG g, gpos;
    {
        g.init(2);
        // 前向星头插，实际遍历顺序为 -1,-2,-3。
        for (int w = -3; w <= -1; ++w) g.add(1, 2, w);
        int src[] = {0, 1, 2};
        assert(SP::spfa(g, src, 1) && SP::dis[2] == -3);
        assert(SP::johnson(g, [](int u, const long long d[]) {
            if (u == 1) assert(d[2] == -3);
        }));
        g.init(2);
        g.add(2, 2, -1);
        assert(SP::spfa(g, src, 1) && !SP::spfa(g, src, 2));
        assert(!SP::johnson(g, [](int, const long long*) { assert(false); }));
        int a[] = {2, INT_MAX};
        assert(mod_shortest_path_count(a, 2, INT_MAX) == 1073741825LL);
        assert(mod_shortest_path_count(a, 1, SP::INF) == SP::INF / 2 + 1);
    }
    // 1. Dijkstra, SPFA, Johnson vs Floyd (random + negative edges + neg cycles + n=1 + disconnected)
    for (int tc = 0; tc < 80; ++tc) {
        int n = 1 + rng() % 8;
        int m = rng() % (n * n + 1);
        g.init(n), gpos.init(n);
        vector<vector<long long>> fl(n + 1, vector<long long>(n + 1, SP::INF));
        vector<vector<long long>> flp(n + 1, vector<long long>(n + 1, SP::INF));
        for (int i = 1; i <= n; ++i) fl[i][i] = flp[i][i] = 0;
        for (int i = 0; i < m; ++i) {
            int u = 1 + rng() % n, v = 1 + rng() % n;
            long long w = int(rng() % 17) - 3;
            g.add(u, v, w);
            fl[u][v] = min(fl[u][v], w);
            long long wp = rng() % 15;
            gpos.add(u, v, wp);
            flp[u][v] = min(flp[u][v], wp);
        }
        for (int k = 1; k <= n; ++k)
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j) {
                    if (fl[i][k] < SP::INF && fl[k][j] < SP::INF)
                        fl[i][j] = min(fl[i][j], fl[i][k] + fl[k][j]);
                    if (flp[i][k] < SP::INF && flp[k][j] < SP::INF)
                        flp[i][j] = min(flp[i][j], flp[i][k] + flp[k][j]);
                }
        for (int s = 1; s <= n; ++s) {
            SP::dijkstra(gpos, s);
            for (int t = 1; t <= n; ++t) assert(SP::dis[t] == flp[s][t]);
        }
        bool neg_cyc = false;
        for (int i = 1; i <= n; ++i)
            if (fl[i][i] < 0) neg_cyc = true;
        int rows = 0;
        bool ok = SP::johnson(g, [&](int i, const long long d[]) {
            ++rows;
            for (int j = 1; j <= n; ++j) assert(d[j] == fl[i][j]);
        });
        assert(ok == !neg_cyc && rows == (ok ? n : 0));
    }

    // 2. Tree Diameter (with negative weights) & O(1) RMQ LCA vs brute
    {
        // 负边权反例（两次 BFS 会从 1 误判）：1 -(-10)- 2, 2 -(5)- 3, 2 -(5)- 4
        {
            static TreeGraph neg_tree;
            neg_tree.init(4);
            neg_tree.add_undirected(1, 2, -10);
            neg_tree.add_undirected(2, 3, 5);
            neg_tree.add_undirected(2, 4, 5);
            auto [dlen, ends] = tree_diameter(neg_tree);
            assert(dlen == 10 && ((ends.first == 3 && ends.second == 4) ||
                                  (ends.first == 4 && ends.second == 3)));
            neg_tree.init(3);
            neg_tree.add_undirected(1, 2, -5);
            neg_tree.add_undirected(2, 3, -3);
            auto [zlen, zends] = tree_diameter(neg_tree);
            assert(zlen == 0 && zends.first == zends.second);
        }
        for (int tc = 0; tc < 80; ++tc) {
            int n = 1 + rng() % 12;
            vector<vector<pair<int, long long>>> tw(n + 1);
            static TreeGraph tree;
            tree.init(n);
            vector<int> par(n + 1), dep(n + 1);
            for (int v = 2; v <= n; ++v) {
                int p = 1 + rng() % (v - 1);
                // 覆盖全负权、正负混合与非负权三类随机树。
                long long w = tc < 20   ? -1 - int(rng() % 10)
                              : tc < 60 ? int(rng() % 21) - 10
                                        : int(rng() % 20);
                par[v] = p, dep[v] = dep[p] + 1;
                tw[p].push_back({v, w}), tw[v].push_back({p, w});
                tree.add_undirected(p, v, w);
            }
            // Brute diameter via all-pairs BFS (with explicit vis[] for negative weights)
            long long best_d = 0;
            vector<vector<long long>> dist_mat(n + 1, vector<long long>(n + 1, 0));
            for (int s = 1; s <= n; ++s) {
                vector<char> vis(n + 1, 0);
                queue<int> q;
                vis[s] = 1, q.push(s);
                while (!q.empty()) {
                    int u = q.front();
                    q.pop();
                    best_d = max(best_d, dist_mat[s][u]);
                    for (auto [v, w] : tw[u])
                        if (!vis[v]) {
                            vis[v] = 1;
                            dist_mat[s][v] = dist_mat[s][u] + w;
                            q.push(v);
                        }
                }
            }
            auto [dlen, ends] = tree_diameter(tree);
            assert(dlen == best_d);
            assert(1 <= ends.first && ends.first <= n && 1 <= ends.second &&
                   ends.second <= n);
            assert(dist_mat[ends.first][ends.second] == dlen);
            ELCA::build(tree);
            for (int u = 1; u <= n; ++u)
                for (int v = 1; v <= n; ++v) {
                    int a = u, b = v;
                    while (dep[a] > dep[b]) a = par[a];
                    while (dep[b] > dep[a]) b = par[b];
                    while (a != b) a = par[a], b = par[b];
                    assert(ELCA::query(u, v) == a);
                }
        }
    }

    // 3. Kth shortest path & Mod shortest path vs brute
    for (int tc = 0; tc < 40; ++tc) {
        int n = 2 + rng() % 5;
        g.init(n);
        for (int u = 1; u <= n; ++u)
            for (int v = u + 1; v <= n; ++v)
                for (int e = 0; e < 2; ++e)
                    if (rng() % 2) g.add(u, v, 1 + rng() % 10);
        vector<long long> all_paths;
        function<void(int, long long)> dfs = [&](int u, long long d) {
            if (u == n) { all_paths.push_back(d); return; }
            for (int i = g.head[u]; i; i = g.line[i].next)
                dfs(g.line[i].v, d + g.line[i].val);
        };
        dfs(1, 0);
        sort(all_paths.begin(), all_paths.end());
        for (int k = 1; k <= min(6, (int)all_paths.size() + 2); ++k) {
            long long exp = k <= (int)all_paths.size() ? all_paths[k - 1] : -1;
            assert(kth_shortest_path(g, 1, n, k) == exp);
        }
        int cnt = 1 + rng() % 3;
        vector<int> a(cnt);
        for (int& x : a) x = 2 + rng() % 9;
        int L = rng() % 60;
        vector<bool> ok(L + 1);
        ok[0] = true;
        for (int i = 0; i <= L; ++i)
            if (ok[i])
                for (int x : a)
                    if (i + x <= L) ok[i + x] = true;
        int exp_c = (int)count(ok.begin(), ok.end(), true);
        assert(mod_shortest_path_count(a.data(), cnt, L) == exp_c);
    }

    // 4. Centroid decomposition vs O(n^2) all-pairs (multi-test + n=1 + K=0)
    for (int tc = 0; tc < 80; ++tc) {
        int n = 1 + rng() % 18;
        CD::init(n);
        vector<vector<pair<int, int>>> g(n + 1);
        for (int v = 2; v <= n; ++v) {
            int p = 1 + rng() % (v - 1), w = rng() % 10;
            CD::g.add_undirected(p, v, w);
            g[p].push_back({v, w}), g[v].push_back({p, w});
        }
        int K = tc == 0 ? 0 : (int)(rng() % 25);
        long long brute = 0;
        for (int s = 1; s <= n; ++s) {
            vector<int> d(n + 1, -1);
            queue<int> q;
            d[s] = 0, q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                if (u > s && d[u] <= K) ++brute;
                for (auto [v, w] : g[u])
                    if (d[v] == -1) d[v] = d[u] + w, q.push(v);
            }
        }
        assert(centroid_decomp_pairs(n, K) == brute);
    }

    // 5. Steiner tree vs brute subset edge enumeration
    for (int tc = 0; tc < 30; ++tc) {
        int n = 3 + rng() % 4;
        vector<array<int, 3>> es;
        g.init(n);
        for (int u = 1; u <= n; ++u)
            for (int v = u + 1; v <= n; ++v)
                if (rng() % 2 || v == u + 1) {
                    int w = 1 + rng() % 10;
                    es.push_back({u, v, w});
                    g.add_undirected(u, v, w);
                }
        vector<int> keys = {1, n};
        if (n >= 4) keys.push_back(2);
        long long brute = 1LL << 60;
        int m = (int)es.size();
        for (int mask = 0; mask < (1 << m); ++mask) {
            long long sum = 0;
            vector<int> fa(n + 1);
            iota(fa.begin(), fa.end(), 0);
            function<int(int)> f = [&](int x) { return fa[x] == x ? x : fa[x] = f(fa[x]); };
            for (int i = 0; i < m; ++i)
                if (mask >> i & 1) fa[f(es[i][0])] = f(es[i][1]), sum += es[i][2];
            bool ok = true;
            for (int k : keys)
                if (f(k) != f(keys[0])) ok = false;
            if (ok) brute = min(brute, sum);
        }
        assert(steiner_tree(g, keys.data(), keys.size()) == brute);
    }

    // 6. Bounded flow: feasible max/min + infeasible cases + multi-test
    {
        BF::init(4);
        BF::add(1, 2, 2, 5), BF::add(1, 3, 1, 4), BF::add(2, 4, 1, 3);
        BF::add(3, 4, 2, 5), BF::add(2, 3, 0, 2);
        assert(BF::solve(1, 4, false) == 8);
        BF::init(4);
        BF::add(1, 2, 2, 5), BF::add(1, 3, 1, 4), BF::add(2, 4, 1, 3);
        BF::add(3, 4, 2, 5), BF::add(2, 3, 0, 2);
        assert(BF::solve(1, 4, true) == 3);
        // Infeasible lower bound
        BF::init(3);
        BF::add(1, 2, 5, 6), BF::add(2, 3, 0, 3);
        assert(BF::solve(1, 3, false) == -1);
    }

    // 7. Stoer-Wagner & Gomory-Hu vs 2^(n-1)-1 brute cut enumeration (incl. disconnected)
    for (int tc = 0; tc < 60; ++tc) {
        int n = 2 + rng() % 6;
        vector<vector<long long>> g(n + 1, vector<long long>(n + 1));
        vector<array<long long, 3>> es;
        for (int u = 1; u <= n; ++u)
            for (int v = u + 1; v <= n; ++v)
                if (rng() % 2) {
                    long long w = 1 + rng() % 9;
                    g[u][v] = g[v][u] = w;
                    es.push_back({u, v, w});
                }
        long long global_min = LLONG_MAX;
        vector<vector<long long>> pair_min(n + 1, vector<long long>(n + 1, LLONG_MAX));
        for (int mask = 1; mask < (1 << n) - 1; ++mask) {
            long long cut = 0;
            for (int u = 1; u <= n; ++u)
                if (mask >> (u - 1) & 1)
                    for (int v = 1; v <= n; ++v)
                        if (!(mask >> (v - 1) & 1)) cut += g[u][v];
            global_min = min(global_min, cut);
            for (int u = 1; u <= n; ++u)
                if (mask >> (u - 1) & 1)
                    for (int v = 1; v <= n; ++v)
                        if (!(mask >> (v - 1) & 1))
                            pair_min[u][v] = pair_min[v][u] = min(pair_min[u][v], cut);
        }
        static long long mat[SW_N][SW_N];
        for (int i = 1; i <= n; i++) copy_n(g[i].data() + 1, n, mat[i] + 1);
        assert(stoer_wagner(n, mat) == global_min);
        auto tr = gomory_hu(n, es);
        assert((int)tr.size() == n - 1);
        vector<vector<pair<int, long long>>> adj(n + 1);
        for (auto [u, v, w] : tr) adj[u].push_back({v, w}), adj[v].push_back({u, w});
        for (int s = 1; s <= n; ++s) {
            vector<long long> mn(n + 1, -1);
            queue<int> q;
            mn[s] = LLONG_MAX, q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto [v, w] : adj[u])
                    if (mn[v] == -1) mn[v] = min(mn[u], w), q.push(v);
            }
            for (int t = 1; t <= n; ++t)
                if (s != t) assert(mn[t] == pair_min[s][t]);
        }
        // 校验完整割树性质：删去每条树边 (u, v, w) 所得点集划分的割容量等于 w
        for (int ei = 0; ei < n - 1; ++ei) {
            int eu = (int)tr[ei][0], ev = (int)tr[ei][1];
            long long ew = tr[ei][2];
            vector<bool> side(n + 1, false);
            queue<int> q;
            side[eu] = true, q.push(eu);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto [v, _w] : adj[u]) {
                    if ((u == eu && v == ev) || (u == ev && v == eu)) continue;
                    if (!side[v]) side[v] = true, q.push(v);
                }
            }
            long long cut_cap = 0;
            for (int u = 1; u <= n; ++u)
                if (side[u])
                    for (int v = 1; v <= n; ++v)
                        if (!side[v]) cut_cap += g[u][v];
            assert(cut_cap == ew);
        }
    }

    // 8. Gale-Shapley stable matching: 80 random instances verified for bijection + 0 blocking pairs
    for (int tc = 0; tc < 80; ++tc) {
        int n = 1 + rng() % 10;
        vector<vector<int>> pm(n + 1, vector<int>(n)), pw(n + 1, vector<int>(n));
        vector<vector<int>> rkm(n + 1, vector<int>(n + 1)), rkw(n + 1, vector<int>(n + 1));
        for (int i = 1; i <= n; ++i) {
            iota(pm[i].begin(), pm[i].end(), 1), shuffle(pm[i].begin(), pm[i].end(), rng);
            iota(pw[i].begin(), pw[i].end(), 1), shuffle(pw[i].begin(), pw[i].end(), rng);
            for (int j = 0; j < n; ++j) rkm[i][pm[i][j]] = j, rkw[i][pw[i][j]] = j;
        }
        for (int i = 1; i <= n; i++) {
            copy_n(pm[i].data(), n, SM::pref_m[i]);
            copy_n(pw[i].data(), n, SM::pref_w[i]);
        }
        SM::stable_match(n);
        auto m = SM::match_m;
        vector<int> mw(n + 1);
        for (int u = 1; u <= n; ++u) assert(1 <= m[u] && m[u] <= n && !mw[m[u]]), mw[m[u]] = u;
        for (int u = 1; u <= n; ++u)
            for (int v = 1; v <= n; ++v)
                assert(!(rkm[u][v] < rkm[u][m[u]] && rkw[v][u] < rkw[v][mw[v]]));
    }

    // 9. Dominator tree vs brute-force node-removal reachability (100 random directed graphs)
    for (int tc = 0; tc < 100; ++tc) {
        int n = 1 + rng() % 12;
        DOM::init(n);
        vector<vector<int>> g(n + 1);
        int m = rng() % (n * 3 + 1);
        for (int i = 0; i < m; ++i) {
            int u = 1 + rng() % n, v = 1 + rng() % n;
            DOM::g.add(u, v), g[u].push_back(v);
        }
        DOM::build(1);
        auto reach = [&](int ban) {
            vector<bool> vis(n + 1);
            if (ban == 1) return vis;
            queue<int> q;
            vis[1] = true, q.push(1);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : g[u])
                    if (v != ban && !vis[v]) vis[v] = true, q.push(v);
            }
            return vis;
        };
        auto r0 = reach(0);
        for (int u = 1; u <= n; ++u) {
            assert((DOM::idom[u] != 0) == r0[u]);
            if (!r0[u]) continue;
            // Collect all dominators of u via DOM::idom chain
            vector<bool> chain(n + 1);
            for (int x = u;; x = DOM::idom[x]) {
                chain[x] = true;
                if (x == 1) break;
            }
            for (int d = 1; d <= n; ++d) {
                auto rd = reach(d);
                assert(chain[d] == !rd[u]);
            }
        }
    }

    // 10. C3, C4, Min cycle vs O(n^4) brute force (60 random graphs)
    for (int tc = 0; tc < 60; ++tc) {
        int n = 1 + rng() % 9;
        vector<pair<int, int>> es;
        vector<vector<int>> adj(n + 1, vector<int>(n + 1));
        constexpr long long INF = CYCLE_INF;
        static long long w[CYCLE_N][CYCLE_N];
        for (int i = 1; i <= n; i++) fill_n(w[i] + 1, n, INF);
        for (int i = 1; i <= n; ++i) w[i][i] = 0;
        for (int u = 1; u <= n; ++u)
            for (int v = u + 1; v <= n; ++v)
                if (rng() % 2) {
                    es.push_back({u, v}), adj[u][v] = adj[v][u] = 1;
                    w[u][v] = w[v][u] = 1 + rng() % 15;
                }
        long long c3 = 0, c4 = 0;
        for (int a = 1; a <= n; ++a)
            for (int b = a + 1; b <= n; ++b)
                for (int c = b + 1; c <= n; ++c)
                    c3 += (adj[a][b] && adj[b][c] && adj[a][c]);
        for (int a = 1; a <= n; ++a)
            for (int b = a + 1; b <= n; ++b) {
                long long common = 0;
                for (int c = 1; c <= n; ++c) common += (adj[a][c] && adj[b][c]);
                c4 += common * (common - 1) / 2;
            }
        static Graph cycles;
        cycles.init(n);
        for (auto [u, v] : es) cycles.add_undirected(u, v);
        assert(count_cycles(cycles) == make_pair(c3, c4 / 2));
        // Min cycle vs simple cycle DFS
        long long best_cyc = INF;
        for (int s = 1; s <= n; ++s) {
            vector<bool> vis(n + 1);
            function<void(int, int, int, long long)> dfs = [&](int u, int p, int len, long long d) {
                if (d >= best_cyc) return;
                for (int v = s; v <= n; ++v) {
                    if (v == p || w[u][v] >= INF || v == u) continue;
                    if (v == s && len >= 3) best_cyc = min(best_cyc, d + w[u][v]);
                    else if (v > s && !vis[v]) vis[v] = true, dfs(v, u, len + 1, d + w[u][v]), vis[v] = false;
                }
            };
            vis[s] = true, dfs(s, 0, 1, 0);
        }
        assert(min_cycle_floyd(n, w) == best_cyc);
    }

    // 11. Chordal MCS & Max Clique BK vs 2^n brute (80 random graphs)
    for (int tc = 0; tc < 80; ++tc) {
        int n = 1 + rng() % 10;
        vector<vector<int>> g(n + 1);
        vector<unsigned long long> adj(n);
        for (int u = 1; u <= n; ++u)
            for (int v = u + 1; v <= n; ++v)
                if (rng() % 2) {
                    g[u].push_back(v), g[v].push_back(u);
                    adj[u - 1] |= 1ULL << (v - 1), adj[v - 1] |= 1ULL << (u - 1);
                }
        int brute_clq = 0;
        for (int m = 0; m < (1 << n); ++m) {
            int sz = __builtin_popcount(m);
            if (sz <= brute_clq) continue;
            bool ok = true;
            for (int i = 0; i < n && ok; ++i)
                if (m >> i & 1)
                    if (((adj[i] | (1ULL << i)) & m) != (unsigned long long)m) ok = false;
            if (ok) brute_clq = sz;
        }
        assert(max_clique_bk(n, adj.data()) == brute_clq);
        int peo[12];
        static Graph ch;
        ch.init(n);
        for (int u = 1; u <= n; u++)
            for (int v : g[u]) ch.add(u, v);
        // 直接反复删除邻居成团的点，验证真和假两种结果。
        int rem = (1 << n) - 1;
        while (rem) {
            int prev_mask = rem;
            for (int u = 0; u < n; u++)
                if (rem >> u & 1) {
                    int nb = adj[u] & rem;
                    bool clique = true;
                    for (int v = 0; v < n; v++)
                        if (nb >> v & 1)
                            if ((nb & ~(adj[v] | (1ULL << v))) != 0) clique = false;
                    if (clique) rem ^= 1 << u;
                }
            if (prev_mask == rem) break;
        }
        bool chordal = mcs_chordal(ch, peo);
        assert(chordal == !rem);
        if (chordal) {
            vector<int> pos(n + 1);
            for (int i = 1; i <= n; ++i) pos[peo[i]] = i;
            for (int i = 1; i <= n; ++i) {
                int u = peo[i];
                vector<int> hi;
                for (int v : g[u])
                    if (pos[v] > i) hi.push_back(v);
                for (int a : hi)
                    for (int b : hi)
                        if (a != b) assert(adj[a - 1] >> (b - 1) & 1);
            }
        }
    }

    // 12. LGV lemma on grid graphs vs exact binomial determinant
    {
        for (int R = 2; R <= 4; ++R) {
            int C = 3, N = R * C;
            vector<vector<int>> dag(N + 1);
            for (int r = 0; r < R; ++r)
                for (int c = 0; c < C; ++c) {
                    int u = r * C + c + 1;
                    if (r + 1 < R) dag[u].push_back(u + C);
                    if (c + 1 < C) dag[u].push_back(u + 1);
                }
            // Count disjoint path pairs from (0,0)->(R-2,C-1) and (1,0)->(R-1,C-1) by brute DFS
            int a1 = 1, a2 = C + 1, b1 = (R - 2) * C + C, b2 = (R - 1) * C + C;
            long long brute = 0;
            vector<bool> used(N + 1);
            function<void(int)> dfs2 = [&](int u) {
                if (u == b2) { ++brute; return; }
                for (int v : dag[u])
                    if (!used[v]) dfs2(v);
            };
            function<void(int)> dfs1 = [&](int u) {
                used[u] = true;
                if (u == b1) { if (!used[a2]) dfs2(a2); }
                else for (int v : dag[u]) dfs1(v);
                used[u] = false;
            };
            dfs1(a1);
            static Graph grid;
            grid.init(N);
            for (int u = 1; u <= N; u++)
                for (int v : dag[u]) grid.add(u, v);
            int a[] = {a1, a2}, b[] = {b1, b2};
            assert(lgv_paths(grid, a, b, 2, 998244353) == brute);
        }
    }

    // 13. 回归测试：SPFA 大负环下溢、Johnson 负势能重标权、上下界流最小流/s==t/lo>hi、
    //     Floyd 最小环大权与 INF 溢出、LGV 63 位素数、Stoer-Wagner 对角元溢出
    {
        // SPFA 大负环不回绕漏检
        g.init(20);
        g.add(1, 1, -1000000000000000000LL);
        assert(!SP::spfa(g));
        assert(!SP::johnson(g, [](int, const long long*) { assert(false); }));

        g.init(1000);
        g.add(1, 2, -10000000000000000LL), g.add(2, 1, -10000000000000000LL);
        int s1[] = {0, 1};
        assert(!SP::spfa(g, s1, 1));

        // Johnson 负势能重标权：0 权直连边与大势差不误判不可达或不溢出
        g.init(4);
        g.add(1, 2, 0), g.add(3, 4, -600000000000000000LL);
        g.add(4, 2, -600000000000000000LL);
        assert(SP::johnson(g, [](int u, const long long d[]) {
            if (u == 1) assert(d[2] == 0);
        }));

        g.init(1202);
        g.add(1, 2, 0);
        for (int i = 3; i < 1202; ++i) g.add(i, i + 1, -1000000000000000LL);
        g.add(1202, 2, -1000000000000000LL);
        assert(SP::johnson(g, [](int u, const long long d[]) {
            if (u == 1) assert(d[2] == 0);
        }));

        g.init(902);
        g.add(1, 2, 300000000000000000LL);
        for (int i = 3; i < 902; ++i) g.add(i, i + 1, -10000000000000000LL);
        g.add(902, 2, -10000000000000000LL);
        assert(SP::johnson(g, [](int u, const long long d[]) {
            if (u == 1) assert(d[2] == 300000000000000000LL);
        }));

        // Bounded flow: 最小流不与无解 -1 冲突、s == t 不死循环、lo > hi 判无解
        BF::init(2);
        BF::add(1, 2, 0, 5), BF::add(2, 1, 0, 1);
        assert(BF::solve(1, 2, true) == 0);
        BF::init(2);
        BF::add(1, 2, 0, 5);
        assert(BF::solve(1, 1, false) == 0);
        BF::init(2);
        BF::add(1, 2, 5, 2), BF::add(2, 1, 5, 10);
        assert(!BF::feasible());
        BF::init(2);
        BF::add(1, 2, 5, 2);
        assert(BF::solve(1, 2, false) == -1);

        // min_cycle_floyd: 缺失边 1LL<<62 不溢出、权和 [1<<55, 1<<60) 不误判无环
        static long long cw[CYCLE_N][CYCLE_N];
        for (int i = 1; i <= 4; ++i) fill_n(cw[i] + 1, 4, 1LL << 62), cw[i][i] = 0;
        cw[1][2] = cw[2][1] = cw[2][3] = cw[3][2] = cw[1][3] = cw[3][1] = 10;
        assert(min_cycle_floyd(4, cw) == 30);
        for (int i = 1; i <= 3; ++i) fill_n(cw[i] + 1, 3, 1LL << 60), cw[i][i] = 0;
        long long e16 = 15000000000000000LL;
        cw[1][2] = cw[2][1] = cw[2][3] = cw[3][2] = cw[1][3] = cw[3][1] = e16;
        assert(min_cycle_floyd(3, cw) == 3 * e16);

        // LGV 63 位大素数加减不溢出
        ll P63 = 9223372036854775783LL;
        static Graph lg;
        lg.init(64);
        for (int i = 1; i < 64; ++i) lg.add(i, i + 1), lg.add(i, i + 1);
        int la1[] = {1}, lb1[] = {64};
        assert(lgv_paths(lg, la1, lb1, 1, P63) == 25);
        lg.init(4);
        lg.add(1, 3), lg.add(2, 3);
        for (int i = 0; i < 30; ++i) lg.add(2, 4);
        int la2[] = {1, 2}, lb2[] = {3, 4};
        assert(lgv_paths(lg, la2, lb2, 2, P63) == 30);

        // Stoer-Wagner 对角元不溢出
        static long long swm[SW_N][SW_N];
        for (int i = 1; i <= 4; ++i)
            for (int j = 1; j <= 4; ++j) swm[i][j] = (i == j ? 0 : 2000000000000000000LL);
        assert(stoer_wagner(4, swm) == 6000000000000000000LL);

        // P2 回归测试：Gomory-Hu 完整割树 3 点反例、点分治 n=0 多测清零、Steiner 不连通返回 -1
        {
            vector<array<long long, 3>> es3 = {{1, 3, 24}, {2, 3, 18}};
            auto tr3 = gomory_hu(3, es3);
            assert(tr3.size() == 2);
            long long g3[4][4] = {};
            for (auto [u, v, w] : es3) g3[u][v] += w, g3[v][u] += w;
            vector<vector<int>> adj3(4);
            for (auto [u, v, w] : tr3) adj3[u].push_back((int)v), adj3[v].push_back((int)u);
            for (auto [eu, ev, ew] : tr3) {
                vector<bool> side(4, false);
                queue<int> q;
                side[eu] = true, q.push((int)eu);
                while (!q.empty()) {
                    int u = q.front();
                    q.pop();
                    for (int v : adj3[u])
                        if (!((u == eu && v == ev) || (u == ev && v == eu)) && !side[v])
                            side[v] = true, q.push(v);
                }
                long long cap = 0;
                for (int u = 1; u <= 3; ++u)
                    if (side[u])
                        for (int v = 1; v <= 3; ++v)
                            if (!side[v]) cap += g3[u][v];
                assert(cap == ew);
            }
        }
        CD::init(3);
        CD::g.add_undirected(1, 2, 1), CD::g.add_undirected(2, 3, 1);
        CD::init(0);
        assert(centroid_decomp_pairs(0, 10) == 0);
        g.init(4);
        g.add_undirected(1, 2, 0), g.add_undirected(2, 3, 5);
        int sk[] = {1, 4};
        assert(steiner_tree(g, sk, 2) == -1);
    }
}
