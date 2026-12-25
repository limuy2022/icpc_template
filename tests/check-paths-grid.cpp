#include <cassert>
#include "templates/02-common/forward-star.cpp"
#include "templates/07-graphs/hld.cpp"
#include "templates/07-graphs/tree-diff.cpp"
#include "templates/07-graphs/zero-one-bfs.cpp"
#include "templates/15-data-structures/fenwick-2d.cpp"

static void reg_fenwick_2d() {
    BIT2::init(4, 4);
    BIT2::add(2, 2, 5);
    assert(BIT2::sum(-1, 2) == 0);
    assert(BIT2::sum(2, -1) == 0);
    assert(BIT2::rect(0, 1, 2, 2) == 5);
    assert(BIT2::rect(3, 1, 2, 2) == 0);
    assert(BIT2::rect(1, 3, 2, 2) == 0);
}

int main() {
    reg_fenwick_2d();
    mt19937 rng(1427);
    static Graph g, adj;
    adj.init(3);
    adj.add(1, 2, 0);
    adj.add(2, 3, 0);
    adj.add(1, 3, 1);
    int sources[] = {0, 1, 1};
    BFS01::bfs01(adj, sources, 2);
    assert(BFS01::dis[3] == 0);
    BFS01::bfs01(adj, sources, 0);
    assert(BFS01::dis[3] == INT_MAX);
    BIT2::init(BIT2::BIT2_N - 1, BIT2::BIT2_M - 1);
    BIT2::add(BIT2::n, BIT2::m, 7);
    assert(BIT2::sum(BIT2::n, BIT2::m) == 7);
    BIT2::init(1, 1);
    BIT2::add(1, 1, -2);
    BIT2::init(BIT2::BIT2_N - 1, BIT2::BIT2_M - 1);
    assert(BIT2::sum(BIT2::n, BIT2::m) == 0);
    for (int tc = 0; tc < 150; tc++) {
        int n = 1 + rng() % 15, m = 1 + rng() % 13;
        adj.init(n);
        int src[16], cnt = 0;
        int dist[16][16] = {};
        g.init(n);
        for (int i = 1; i <= n; i++) {
            if (i > 1) g.add_undirected(i, 1 + rng() % (i - 1));
            if (rng() % 3 == 0) src[++cnt] = i;
            for (int j = 1; j <= n; j++) {
                dist[i][j] = i == j ? 0 : 100;
                if (rng() % 5 == 0) {
                    int w = rng() % 2;
                    adj.add(i, j, w);
                    dist[i][j] = min(dist[i][j], w);
                }
            }
        }
        for (int k = 1; k <= n; k++)
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        BFS01::bfs01(adj, src, cnt);
        for (int i = 1; i <= n; i++) {
            int best = 100;
            for (int j = 1; j <= cnt; ++j) best = min(best, dist[src[j]][i]);
            assert(BFS01::dis[i] == (best == 100 ? INT_MAX : best));
        }
        for (bool edge : {false, true}) {
            int root = 1 + rng() % n;
            TD::init(g, root);
            TD::reroot();
            long long want[16] = {};
            for (int s = 1; s <= n; s++) {
                int pre[16] = {}, dep[16] = {}, tot = 0;
                queue<int> q;
                q.push(s);
                while (!q.empty()) {
                    int u = q.front();
                    q.pop();
                    tot += dep[u];
                    for (int e = g.head[u]; e; e = g.line[e].next) {
                        int v = g.line[e].v;
                        if (v != pre[u]) pre[v] = u, dep[v] = dep[u] + 1, q.push(v);
                    }
                }
                assert(TD::sum[s] == tot);
                int t = 1 + rng() % n, w = int(rng() % 23) - 11;
                TD::add(s, t, w, edge);
                for (int u = t; u != s; u = pre[u]) {
                    int v = pre[u];
                    want[edge && HLD::fa[v] == u ? v : u] += w;
                }
                if (!edge) want[s] += w;
            }
            TD::finish();
            for (int i = 1; i <= n; i++) assert(TD::d[i] == want[i]);
        }
        BIT2::init(n, m);
        int a[16][16] = {};
        for (int z = 0; z < 100; z++) {
            int x = 1 + rng() % n, y = 1 + rng() % m, w = int(rng() % 31) - 15;
            BIT2::add(x, y, w);
            a[x][y] += w;
            int u = 1 + rng() % n, v = 1 + rng() % m;
            if (u < x) swap(u, x);
            if (v < y) swap(v, y);
            int s = 0;
            for (int i = x; i <= u; i++)
                for (int j = y; j <= v; j++) s += a[i][j];
            assert(BIT2::rect(x, y, u, v) == s);
        }
    }
}
