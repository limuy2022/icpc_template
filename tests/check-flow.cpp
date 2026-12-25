#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/02-common/forward-star.cpp"
#include "templates/07-graphs/min-cost-flow.cpp"
using MCF::min_cost_flow;
#include "templates/07-graphs/min-cost-flow-ext.cpp"
#include "templates/07-graphs/dinic.cpp"
#undef int

int main() {
    mt19937 rng(709);
    for (int trial = 0; trial < 220; ++trial) {
        n = 2 + rng() % 5;
        s = 1;
        t = n;
        cnt = 1;
        memset(head, 0, sizeof head);
        MCF::init(n);
        struct Arc {
            int from, to, capacity, cost;
        };
        vector<Arc> arcs;
        for (int u = 1; u < n; ++u)
            for (int v = u + 1; v <= n; ++v)
                if (rng() % 3 == 0 && arcs.size() < 8) {
                    int cap = 1 + rng() % 2, cost = int(rng() % 9) - 4;
                    arcs.push_back({u, v, cap, cost});
                    add(u, v, cap);
                    add(v, u, 0);
                    MCF::add(u, v, cap, cost);
                }
        ll best_cut = LLONG_MAX;
        auto cut_value = [&](int mask) {
            ll total = 0;
            for (auto arc : arcs)
                if ((mask >> arc.from & 1) && !(mask >> arc.to & 1))
                    total += arc.capacity;
            return total;
        };
        for (int mask = 0; mask < (1 << (n + 1)); ++mask)
            if ((mask >> s & 1) && !(mask >> t & 1))
                best_cut = min(best_cut, cut_value(mask));
        assert(dinic() == best_cut);
        int mask = 0;
        for (int u = 1; u <= n; ++u) mask |= int(depth[u] >= 0) << u;
        assert(depth[s] >= 0 && depth[t] < 0 && cut_value(mask) == best_cut);
        int balance[7]{};
        int best_flow = -1, best_cost = 0, any_cost = INT_MAX;
        auto enumerate = [&](auto&& self, size_t index, int cost) -> void {
            if (index == arcs.size()) {
                for (int u = 2; u < t; ++u)
                    if (balance[u]) return;
                int flow = balance[t];
                any_cost = min(any_cost, cost);
                if (flow > best_flow || (flow == best_flow && cost < best_cost)) {
                    best_flow = flow;
                    best_cost = cost;
                }
                return;
            }
            auto arc = arcs[index];
            for (int amount = 0; amount <= arc.capacity; ++amount) {
                balance[arc.from] -= amount;
                balance[arc.to] += amount;
                self(self, index + 1, cost + amount * arc.cost);
                balance[arc.from] += amount;
                balance[arc.to] -= amount;
            }
        };
        enumerate(enumerate, 0, 0);
        auto [flow, cost] = min_cost_flow(s, t);
        assert(flow == best_flow && cost == best_cost);

        // Verify allow_stop=true (minimum-cost arbitrary flow)
        MCF::init(n);
        for (auto arc : arcs) MCF::add(arc.from, arc.to, arc.capacity, arc.cost);
        auto [aflow, acost] = min_cost_flow(s, t, LLONG_MAX, true);
        assert(acost == any_cost && aflow >= 0);

        // Verify BMCF::solve with general cyclic negative-cost edges + lower bounds
        int bn = 2 + rng() % 4;
        struct BArc {
            int u, v, lo, hi, cost;
        };
        vector<BArc> barcs;
        BMCF::init(bn);
        for (int i = 0; i < 6; ++i) {
            int u = 1 + rng() % bn, v = 1 + rng() % bn;
            if (u == v) continue;
            int lo = rng() % 2, hi = lo + rng() % 3;
            int c = int(rng() % 9) - 4; // allows negative cycles
            barcs.push_back({u, v, lo, hi, c});
            BMCF::add(u, v, lo, hi, c);
        }
        int bbal[7]{};
        int bf_max = -1, bc_min = INT_MAX;
        auto enum_b = [&](auto&& self, size_t idx, int c) -> void {
            if (idx == barcs.size()) {
                for (int u = 2; u < bn; ++u)
                    if (bbal[u]) return;
                int f = bbal[bn];
                if (f < 0) return;
                if (f > bf_max || (f == bf_max && c < bc_min)) bf_max = f, bc_min = c;
                return;
            }
            auto e = barcs[idx];
            for (int f = e.lo; f <= e.hi; ++f) {
                bbal[e.u] -= f, bbal[e.v] += f;
                self(self, idx + 1, c + f * e.cost);
                bbal[e.u] += f, bbal[e.v] -= f;
            }
        };
        enum_b(enum_b, 0, 0);
        auto [gf, gc] = BMCF::solve(1, bn);
        assert(gf == bf_max && (bf_max == -1 || gc == bc_min));
    }

    // General directed graphs with cycles, bidirectional & parallel edges, negative costs (no neg cycles), and flow limit
    for (int trial = 0; trial < 200; ++trial) {
        int N = 2 + rng() % 8;
        int S = 1 + rng() % N, T = 1 + rng() % N;
        while (T == S) T = 1 + rng() % N;
        n = N, s = S, t = T, cnt = 1;
        fill_n(head + 1, N, 0);
        MCF::init(N);

        // Random node potentials ensure no negative cycles even with negative edge costs
        vector<int> pot(N + 1);
        for (int i = 1; i <= N; ++i) pot[i] = int(rng() % 21) - 10;

        struct E {
            int u, v, cap, cost;
        };
        vector<E> es;
        int m = rng() % (N * 3 + 1);
        for (int i = 0; i < m; ++i) {
            int u = 1 + rng() % N, v = 1 + rng() % N;
            if (u == v) continue;
            int cap = 1 + rng() % 6;
            int cost = (trial % 2 == 0) ? (int)(rng() % 10) : (pot[v] - pot[u] + int(rng() % 6));
            es.push_back({u, v, cap, cost});
            add(u, v, cap), add(v, u, 0);
            MCF::add(u, v, cap, cost);
        }

        // Dinic vs min-cut enumeration on general directed graph
        ll best_cut = LLONG_MAX;
        for (int mask = 0; mask < (1 << N); ++mask) {
            if (!((mask >> (S - 1)) & 1) || ((mask >> (T - 1)) & 1)) continue;
            ll cut = 0;
            for (auto& e : es)
                if (((mask >> (e.u - 1)) & 1) && !((mask >> (e.v - 1)) & 1)) cut += e.cap;
            best_cut = min(best_cut, cut);
        }
        ll dflow = dinic();
        assert(dflow == best_cut);

        // Brute Bellman-Ford successive shortest path for MCMF (with optional flow limit)
        ll lim = (trial % 3 == 0) ? (ll)(rng() % (dflow + 2)) : LLONG_MAX;
        struct RE {
            int to, rev, cap, cost;
        };
        vector<vector<RE>> adj(N + 1);
        for (auto& e : es) {
            int a = (int)adj[e.u].size(), b = (int)adj[e.v].size();
            adj[e.u].push_back({e.v, b, e.cap, e.cost});
            adj[e.v].push_back({e.u, a, 0, -e.cost});
        }
        ll ref_flow = 0, ref_cost = 0;
        const ll BINF = LLONG_MAX / 4;
        while (ref_flow < lim) {
            vector<ll> dist(N + 1, BINF);
            vector<int> pv(N + 1, -1), pe(N + 1, -1);
            dist[S] = 0;
            for (int it = 0; it < N - 1; ++it) {
                bool upd = false;
                for (int u = 1; u <= N; ++u)
                    if (dist[u] < BINF)
                        for (int i = 0; i < (int)adj[u].size(); ++i) {
                            auto& e = adj[u][i];
                            if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                                dist[e.to] = dist[u] + e.cost;
                                pv[e.to] = u, pe[e.to] = i;
                                upd = true;
                            }
                        }
                if (!upd) break;
            }
            if (dist[T] == BINF) break;
            ll push = lim - ref_flow;
            for (int v = T; v != S; v = pv[v]) push = min(push, (ll)adj[pv[v]][pe[v]].cap);
            for (int v = T; v != S; v = pv[v]) {
                auto& e = adj[pv[v]][pe[v]];
                e.cap -= (int)push;
                adj[v][e.rev].cap += (int)push;
            }
            ref_flow += push;
            ref_cost += push * dist[T];
        }
        auto [got_flow, got_cost] = min_cost_flow(S, T, lim);
        assert(got_flow == ref_flow && got_cost == (i128)ref_cost);
        if (lim == LLONG_MAX) assert(got_flow == dflow);
    }

    // 回归测试：MCF 正负大权不截断/溢出、零残量边不溢出、重复增量调用不退化 2^K、
    // BMCF lo > hi 判无解、Dinic s == t 不死循环
    {
        MCF::init(2);
        MCF::add(1, 2, 1, -1200000000000000000LL);
        MCF::add(1, 2, 1, 1200000000000000000LL);
        auto [f1, c1] = min_cost_flow(1, 2);
        assert(f1 == 2 && c1 == 0);

        MCF::init(12);
        for (int i = 1; i <= 6; ++i) MCF::add(i, i + 1, 1, -1000000000000000000LL);
        MCF::add(1, 8, 1, 400000000000000000LL);
        for (int i = 8; i <= 11; ++i) MCF::add(i, i + 1, 1, 400000000000000000LL);
        MCF::add(12, 7, 1, 2000000000000000000LL);
        auto [f2, c2] = min_cost_flow(1, 7);
        assert(f2 == 2 && c2 == (i128)-2000000000000000000LL);

        MCF::init(9);
        for (int i = 1; i <= 7; ++i) MCF::add(i, i + 1, 1, -1000000000000000000LL);
        MCF::add(9, 8, 1, 1000000000000000000LL);
        auto [f3, c3] = min_cost_flow(1, 8);
        assert(f3 == 1 && c3 == (i128)-7000000000000000000LL);

        // 增量两次调用 MCF（全非负权初始边）：修复后重置 neg=true 毫秒级，旧版退化 O(2^K)
        {
            int K = 22, S = 1, T = 2;
            auto X = [&](int i) { return 3 + i; };
            auto Y = [&](int i) { return 4 + K + i; };
            MCF::init(4 + 2 * K);
            for (int i = 0; i < K; ++i) {
                ll wi = 1LL << (K - 1 - i);
                MCF::add(S, X(i + 1), 1, 0);
                MCF::add(X(i + 1), Y(i), 1, 2 * wi);
                MCF::add(Y(i), T, 1, 0);
                MCF::add(X(i), X(i + 1), 1, 0);
                MCF::add(X(i), Y(i), 1, wi);
            }
            MCF::add(S, X(0), 1, 10LL << K);
            MCF::add(X(K), T, 1, 10LL << K);
            auto [fa, ca] = min_cost_flow(S, T, K);
            auto t0 = chrono::steady_clock::now();
            auto [fb, cb] = min_cost_flow(S, T, 1);
            auto ms = chrono::duration_cast<chrono::milliseconds>(
                          chrono::steady_clock::now() - t0)
                          .count();
            assert(fa == K && fb == 1 && ms < 200);
        }

        BMCF::init(2);
        BMCF::add(1, 2, 5, 3, 1), BMCF::add(2, 1, 0, 10, 1);
        assert(!BMCF::feasible().first);
        BMCF::init(2);
        BMCF::add(1, 2, 5, 3, 1);
        assert(BMCF::solve(1, 2).first == -1);

        n = 2, s = 1, t = 1, cnt = 1;
        fill_n(head + 1, 2, 0);
        assert(dinic() == 0);
    }
}
