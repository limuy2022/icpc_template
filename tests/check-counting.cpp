#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/02-common/forward-star.cpp"
#include "templates/04-huffman/huffman.cpp"
#include "templates/08-counting/burnside.cpp"
#include "templates/08-counting/catalan.cpp"
#include "templates/08-counting/connected-labeled-graphs.cpp"
#include "templates/08-counting/derangements.cpp"
#include "templates/08-counting/matrix-tree.cpp"
#include "templates/09-game-theory/wythoff.cpp"

int main() {
    ll cat[8], der[8], mod = 1000000007;
    catalan_numbers(7, mod, cat);
    derangements(7, mod, der);
    for (int n = 0; n <= 7; ++n) {
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        int count = 0, balanced = 0;
        do {
            bool fixed = false;
            for (int i = 0; i < n; ++i) fixed |= order[i] == i;
            count += !fixed;
        } while (next_permutation(order.begin(), order.end()));
        for (int mask = 0; mask < (1 << (2 * n)); ++mask) {
            int height = 0;
            bool valid = true;
            for (int i = 0; i < 2 * n; ++i) {
                height += (mask >> i & 1) ? 1 : -1;
                valid &= height >= 0;
            }
            balanced += valid && height == 0;
        }
        assert(der[n] == count && cat[n] == balanced);
    }

    auto conn = connected_labeled_graphs(5, mod);
    for (int n = 1; n <= 5; ++n) {
        vector<pair<int, int>> edges;
        int index[5][5]{};
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        for (int u = 0; u < n; ++u)
            for (int v = u + 1; v < n; ++v) {
                index[u][v] = index[v][u] = edges.size();
                edges.emplace_back(u, v);
            }
        auto connected = [&](int mask) {
            int seen = 1;
            for (int pass = 0; pass < n; ++pass)
                for (size_t i = 0; i < edges.size(); ++i)
                    if (mask >> i & 1) {
                        auto [u, v] = edges[i];
                        int both = (1 << u) | (1 << v);
                        if (seen & both) seen |= both;
                    }
            return seen == (1 << n) - 1;
        };
        int count = 0;
        set<int> classes;
        for (int mask = 0; mask < (1 << edges.size()); ++mask) {
            count += connected(mask);
            int representative = mask;
            do {
                int renamed = 0;
                for (size_t i = 0; i < edges.size(); ++i)
                    if (mask >> i & 1) {
                        auto [u, v] = edges[i];
                        renamed |= 1 << index[order[u]][order[v]];
                    }
                representative = min(representative, renamed);
            } while (next_permutation(order.begin(), order.end()));
            classes.insert(representative);
            if (mask % 17 != 0) continue;
            ForwardStar<ll> graph(n);
            for (size_t i = 0; i < edges.size(); ++i)
                if (mask >> i & 1)
                    graph.add_undirected(edges[i].first + 1, edges[i].second + 1, 1);
            int trees = 0;
            for (int sub = mask;; sub = (sub - 1) & mask) {
                trees += __builtin_popcount((unsigned)sub) == n - 1 && connected(sub);
                if (!sub) break;
            }
            assert(spanning_tree_count(graph, mod) == trees);
        }
        assert(conn[n] == count &&
               unlabeled_simple_graphs(n, mod) == (ll)classes.size());
    }

    bool win[40][40]{};
    for (int a = 0; a < 40; ++a)
        for (int b = 0; b < 40; ++b) {
            for (int i = 0; i < a; ++i) win[a][b] |= !win[i][b];
            for (int j = 0; j < b; ++j) win[a][b] |= !win[a][j];
            for (int d = 1; d <= min(a, b); ++d) win[a][b] |= !win[a - d][b - d];
            assert(wythoff_losing(a, b) == !win[a][b]);
        }

    mt19937 rng(804);
    auto brute_huffman = [](auto&& self, vector<ll> weights) -> ll {
        if (weights.size() <= 1) return 0;
        ll best = LLONG_MAX;
        for (size_t u = 0; u < weights.size(); ++u)
            for (size_t v = u + 1; v < weights.size(); ++v) {
                auto next = weights;
                next[u] += next[v];
                next.erase(next.begin() + v);
                best = min(best, next[u] + self(self, next));
            }
        return best;
    };
    for (int trial = 0; trial < 100; ++trial) {
        vector<ll> weights(rng() % 7);
        for (ll& x : weights) x = 1 + rng() % 10;
        build_huffman(weights);
        auto codes = huffman_codes(weights.size());
        ll cost = 0;
        for (size_t i = 0; i < codes.size(); ++i) {
            cost += weights[i] * codes[i].size();
            for (size_t j = 0; j < codes.size(); ++j)
                if (i != j) assert(codes[j].compare(0, codes[i].size(), codes[i]) != 0);
        }
        assert(huff_cost == cost && cost == brute_huffman(brute_huffman, weights));
    }
}
