#include <cassert>
#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/02-common/forward-star.cpp"
#include "templates/15-data-structures/dsu.cpp"
using DSU::unite;
#include "templates/07-graphs/scc.cpp"
#include "templates/07-graphs/two-sat.cpp"
#include "templates/07-graphs/undirected-cuts.cpp"
using CUT::build_cuts;
using CUT::bridge;
using CUT::cut;
#include "templates/07-graphs/block-cut-forest.cpp"
#include "templates/07-graphs/edge-bcc.cpp"
#include "templates/07-graphs/bipartite-color.cpp"
#include "templates/07-graphs/kuhn.cpp"
using KUHN::kuhn;
#include "templates/07-graphs/hopcroft-karp.cpp"
using HK::hopcroft_karp;
#include "templates/07-graphs/minimum-vertex-cover.cpp"
#include "templates/07-graphs/hungarian.cpp"
using KM::hungarian;
using KM::assignment;
#include "templates/07-graphs/hld.cpp"
using HLD::rev;
using HLD::sub;
#include "templates/07-graphs/dsu-on-tree.cpp"
#include "templates/07-graphs/tree-centroid.cpp"
#include "templates/07-graphs/tree-hash.cpp"
#include "templates/07-graphs/range-add-sum.cpp"
#include "templates/09-game-theory/cyclic-game.cpp"
#include "templates/09-game-theory/sprague-grundy.cpp"

void check_directed(mt19937& rng) {
    int n = 1 + rng() % 7;
    bool reach[8][8]{};
    SCC::init(n);
    Graph directed(n), dag(n);
    vector<vector<int>> adj(n + 1), higher(n + 1);
    for (int u = 1; u <= n; ++u) {
        reach[u][u] = true;
        for (int v = 1; v <= n; ++v)
            if (rng() % 4 == 0) {
                SCC::add(u, v);
                reach[u][v] = true;
                directed.add(u, v);
                adj[u].push_back(v);
                if (u < v) {
                    dag.add(u, v);
                    higher[u].push_back(v);
                }
            }
    }
    for (int k = 1; k <= n; ++k)
        for (int u = 1; u <= n; ++u)
            for (int v = 1; v <= n; ++v) reach[u][v] |= reach[u][k] && reach[k][v];
    SCC::build();
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v)
            assert((SCC::id[u] == SCC::id[v]) == (reach[u][v] && reach[v][u]));

    game_outcomes(directed);
    vector<int> result(n + 1);
    for (int round = 0; round <= n; ++round) {
        auto previous = result;
        for (int u = 1; u <= n; ++u) {
            if (any_of(adj[u].begin(), adj[u].end(),
                       [&](int v) { return previous[v] == -1; }))
                result[u] = 1;
            else if (all_of(adj[u].begin(), adj[u].end(),
                            [&](int v) { return previous[v] == 1; }))
                result[u] = -1;
        }
    }
    assert(equal(result.begin() + 1, result.end(), outcome + 1));
    sg_dag(dag);
    for (int u = n; u >= 1; --u) {
        set<int> children;
        for (int v : higher[u]) children.insert(result[v]);
        result[u] = 0;
        while (children.count(result[u])) ++result[u];
        assert(sg[u] == result[u]);
    }

    SCC::init(2 * n);
    vector<tuple<int, bool, int, bool>> clauses;
    for (unsigned j = rng() % 18; j; --j) {
        int u = 1 + rng() % n, v = 1 + rng() % n;
        bool a = rng() % 2, b = rng() % 2;
        add_or(u, a, v, b);
        clauses.emplace_back(u, a, v, b);
    }
    auto valid = [&](int mask) {
        for (auto [u, a, v, b] : clauses)
            if (((mask >> (u - 1)) & 1) != a && ((mask >> (v - 1)) & 1) != b)
                return false;
        return true;
    };
    bool exists = false;
    for (int mask = 0; mask < (1 << n); ++mask) exists |= valid(mask);
    assert(solve_2sat(n) == exists);
    if (exists) {
        int mask = 0;
        for (int u = 1; u <= n; ++u) mask |= sat_value[u] << (u - 1);
        assert(valid(mask));
    }
}

void check_undirected(mt19937& rng) {
    int n = 1 + rng() % 7;
    Graph g(n);
    vector<pair<int, int>> edges{{0, 0}};
    DSU::init(n);
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v < u; ++v)
            for (int j = rng() % 3 == 0 ? 1 + rng() % 2 : 0; j; --j) {
                CUT::add(g, u, v);
                edges.emplace_back(u, v);
                unite(u, v);
            }
    auto components = [&](int skip_vertex, int skip_edge, bool skip_bridges) {
        vector<int> id(n + 1);
        int count = 0;
        for (int root = 1; root <= n; ++root)
            if (root != skip_vertex && !id[root]) {
                vector<int> todo{root};
                id[root] = ++count;
                for (size_t next = 0; next < todo.size(); ++next)
                    for (size_t i = 1; i < edges.size(); ++i) {
                        if ((int)i == skip_edge || (skip_bridges && bridge[i]))
                            continue;
                        auto [u, v] = edges[i];
                        if (v == todo[next]) swap(u, v);
                        if (u == todo[next] && v != skip_vertex && !id[v]) {
                            todo.push_back(v);
                            id[v] = count;
                        }
                    }
            }
        return pair{count, id};
    };
    auto [base, id] = components(0, 0, false);
    build_cuts(g);
    for (int u = 1; u <= n; ++u) {
        assert(bool(cut[u]) == (components(u, 0, false).first > base));
        for (int v = 1; v <= n; ++v)
            assert((DSU::find(u) == DSU::find(v)) == (id[u] == id[v]));
    }
    for (size_t i = 1; i < edges.size(); ++i)
        assert(bool(bridge[i]) == (components(0, i, false).first > base));
    auto [num, without_bridges] = components(0, 0, true);
    assert(edge_bcc(g) == num);
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v)
            assert((ebcc_id[u] == ebcc_id[v]) ==
                   (without_bridges[u] == without_bridges[v]));
    Graph forest(0);
    block_cut_forest(g, forest);
    assert(forest.cnt / 2 == forest.n - base);
    for (auto [u, v] : edges)
        if (u) {
            bool found = false;
            for (int i = 0; i < CUT::bc; i++) {
                auto l = CUT::ver + CUT::off[i], r = CUT::ver + CUT::off[i + 1];
                found |= find(l, r, u) != r && find(l, r, v) != r;
            }
            assert(found);
        }
    bool possible = false;
    for (int mask = 0; mask < (1 << n); ++mask)
        possible |= all_of(edges.begin() + 1, edges.end(), [&](auto edge) {
            return ((mask >> (edge.first - 1)) ^ (mask >> (edge.second - 1))) & 1;
        });
    assert(bipartite_color(g) == possible);
}

void check_matching(mt19937& rng) {
    int left = 1 + rng() % 5, right = left + rng() % (7 - left);
    Graph g(left);
    KM::init(left, right);
    int costs[7][7]{};
    bool edge[7][7]{};
    for (int u = 1; u <= left; ++u)
        for (int v = 1; v <= right; ++v) {
            if ((edge[u][v] = rng() % 2)) g.add(u, v);
            costs[u][v] = int(rng() % 31) - 15;
            KM::w[u][v] = costs[u][v];
        }
    vector<int> order(right);
    iota(order.begin(), order.end(), 1);
    int best_match = 0, min_cost = INT_MAX;
    do {
        int matches = 0, cost = 0;
        for (int u = 1; u <= left; ++u) {
            matches += edge[u][order[u - 1]];
            cost += costs[u][order[u - 1]];
        }
        best_match = max(best_match, matches);
        min_cost = min(min_cost, cost);
    } while (next_permutation(order.begin(), order.end()));
    assert(kuhn(g, right) == best_match && hopcroft_karp(g, right) == best_match);
    set<int> used_left;
    for (int v = 1; v <= right; ++v)
        if (KUHN::match[v]) {
            assert(KUHN::match[v] >= 1 && KUHN::match[v] <= left);
            assert(edge[KUHN::match[v]][v]);
            assert(used_left.insert(KUHN::match[v]).second);
        }
    assert((int)used_left.size() == best_match);
    auto [a, b] = minimum_vertex_cover(g, right);
    assert(a.size() + b.size() == (size_t)best_match);
    for (int u = 1; u <= left; ++u)
        for (int v = 1; v <= right; ++v)
            if (edge[u][v])
                assert(count(a.begin(), a.end(), u) || count(b.begin(), b.end(), v));
    assert(hungarian(left, right) == min_cost);
    set<int> columns;
    int assigned_cost = 0;
    for (int u = 1; u <= left; ++u) {
        assert(assignment[u] >= 1 && assignment[u] <= right);
        assert(columns.insert(assignment[u]).second);
        assigned_cost += costs[u][assignment[u]];
    }
    assert(assigned_cost == min_cost);
}

void check_tree(mt19937& rng) {
    int n = 1 + rng() % 30;
    Graph g(n), relabeled(n);
    vector<int> order(n + 1), parent(n + 1, 1), weights(n + 1);
    iota(order.begin(), order.end(), 0);
    shuffle(order.begin() + 1, order.end(), rng);
    for (int v = 2; v <= n; ++v) {
        parent[v] = 1 + rng() % (v - 1);
        g.add_undirected(v, parent[v]);
        relabeled.add_undirected(order[parent[v]], order[v]);
    }
    for (int u = 1; u <= n; ++u) weights[u] = rng() % 7;
    subtree_distinct_colors(g, weights.data(), 7);
    assert(rooted_tree_hash(g, 1, 109) == rooted_tree_hash(relabeled, order[1], 109));
    set<int> expected_centroids;
    for (int u = 1; u <= n; ++u) {
        set<int> colors;
        int size = 0, largest = 0;
        vector<int> child_size(n + 1);
        for (int v = 1; v <= n; ++v) {
            int x = v;
            while (x != 1 && x != u && parent[x] != u) x = parent[x];
            if (x == u || parent[x] == u) {
                colors.insert(weights[v]);
                ++size;
                if (x != u) largest = max(largest, ++child_size[x]);
            }
        }
        assert(sub[u] == size && subtree_colors[u] == (int)colors.size());
        if (max(largest, n - size) <= n / 2) expected_centroids.insert(u);
    }
    int count = tree_centroids(g);
    assert(set<int>(centroid, centroid + count) == expected_centroids);
    SEG::init(n);
    vector<ll> values(n + 1);
    for (int trial = 0; trial < 30; ++trial) {
        int u = 1 + rng() % n, v = 1 + rng() % n;
        set<int> ancestors;
        for (int x = u;; x = parent[x]) {
            ancestors.insert(x);
            if (x == 1) break;
        }
        int lca = v;
        while (!ancestors.count(lca)) lca = parent[lca];
        assert(HLD::lca(u, v) == lca);
        set<int> path{lca}, seen;
        for (int start : {u, v})
            for (int x = start; x != lca; x = parent[x]) path.insert(x);
        ll add = int(rng() % 11) - 5, sum = 0, expected = 0;
        HLD::path(u, v, [&](int l, int r) {
            sum += SEG::get(l, r);
            SEG::add(l, r, add);
            for (int i = l; i < r; ++i) assert(seen.insert(rev[i]).second);
        });
        for (int x : path) {
            expected += values[x];
            values[x] += add;
        }
        assert(sum == expected && seen == path);
    }
}

int main() {
    mt19937 rng(701);
    for (int trial = 0; trial < 150; ++trial) {
        check_directed(rng);
        check_undirected(rng);
        check_matching(rng);
        check_tree(rng);
    }
    // 回归测试：KM 默认缺边权不应与内部 INF 冲突导致读取脏 way[]
    {
        KM::init(3, 3);
        ll def = KM::w[1][3];
        KM::w[1][1] = 30, KM::w[2][1] = 20, KM::w[2][2] = 50;
        ll ret = hungarian(3, 3);
        assert(assignment[1] == 1 && assignment[2] == 2 && assignment[3] == 3);
        assert(ret == def + 80);

        KM::init(4, 4);
        KM::w[1][1] = 30, KM::w[2][1] = 20, KM::w[2][2] = 50, KM::w[4][1] = 0;
        ret = hungarian(4, 4);
        ll actual = 0;
        for (int i = 1; i <= 4; ++i) actual += KM::w[i][assignment[i]];
        assert(ret == actual && ret == 2 * def + 50);
    }
}
