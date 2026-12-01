#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/02-common/forward-star.cpp"
#include "templates/07-graphs/min-cost-flow.cpp"
#include "templates/07-graphs/dinic.cpp"
#include "templates/07-graphs/minimum-cut.cpp"
#undef int

int main() {
    mt19937 rng(709);
    for (int trial = 0; trial < 220; ++trial) {
        n = 2 + rng() % 5;
        s = 1;
        t = n;
        cnt = 1;
        memset(head, 0, sizeof head);
        mcf_init(n);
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
                    mcf_add(u, v, cap, cost);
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
        residual_reachable();
        int mask = 0;
        for (int u = 1; u <= n; ++u) mask |= int(seen[u]) << u;
        assert(seen[s] && !seen[t] && cut_value(mask) == best_cut);
        int balance[7]{};
        int best_flow = -1, best_cost = 0;
        auto enumerate = [&](auto&& self, size_t index, int cost) -> void {
            if (index == arcs.size()) {
                for (int u = 2; u < t; ++u)
                    if (balance[u]) return;
                int flow = balance[t];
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
    }
}
