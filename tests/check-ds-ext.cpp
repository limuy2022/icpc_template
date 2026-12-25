#include <cassert>
#include "templates/15-data-structures/cartesian-tree.cpp"
#include "templates/15-data-structures/dsu-weighted.cpp"
#include "templates/15-data-structures/dsu-rollback.cpp"
#include "templates/15-data-structures/dsu-height.cpp"
#include "templates/15-data-structures/leftist-tree.cpp"
#include "templates/15-data-structures/block-array.cpp"
#include "templates/15-data-structures/cat-tree.cpp"
#include "templates/15-data-structures/seg-beats.cpp"
#include "templates/15-data-structures/splay.cpp"
#include "templates/15-data-structures/persistent-trie.cpp"
#include "templates/15-data-structures/persistent-dsu.cpp"
#include "templates/15-data-structures/persistent-fhq.cpp"
#include "templates/15-data-structures/bit-segtree.cpp"
#include "templates/15-data-structures/kd-tree.cpp"
using KDT::KDPt;
#include "templates/15-data-structures/lct.cpp"
#include "templates/15-data-structures/divide-combine-tree.cpp"

static void reg_bit_segtree() {
    int n = 50000, V = 50000;
    BS::init(n, V);
    vector<int> a(n + 1);
    iota(a.begin() + 1, a.end(), 1);
    mt19937 r2(1517);
    shuffle(a.begin() + 1, a.end(), r2);
    for (int i = 1; i <= n; ++i) BS::add(i, a[i], 1);
    for (int op = 0; op < 5000; ++op) {
        int pos = 1 + (int)(r2() % n), nv = 1 + (int)(r2() % V);
        BS::add(pos, a[pos], -1);
        a[pos] = nv;
        BS::add(pos, nv, 1);
    }
    vector<int> seg(a.begin() + 1, a.begin() + 101);
    sort(seg.begin(), seg.end());
    for (int k : {1, 25, 50, 75, 100}) assert(BS::kth(1, 100, k) == seg[k - 1]);
    BS::init(2, INT_MAX);
    BS::add(1, INT_MAX, 1);
    BS::add(2, INT_MAX - 1, 1);
    assert(BS::kth(1, 2, 1) == INT_MAX - 1);
    assert(BS::kth(1, 2, 2) == INT_MAX);
}

static void reg_seg_beats() {
    long long a2[] = {0, 10, 5};
    SB::build(1, 1, 2, a2);
    SB::upd(1, 1, 2, 1, 2, SB::SB_NEG, true);
    auto q2 = SB::query(1, 1, 2, 1, 2);
    assert(q2.first == 2 * SB::SB_NEG && q2.second == 10);
    long long a4[] = {0, 1, 2, 3, 4};
    SB::build(1, 1, 4, a4);
    SB::upd(1, 1, 4, 1, 0, 5, false);
    SB::upd(1, 1, 4, 5, 6, 1, true);
    assert((SB::query(1, 1, 4, 1, 0) == pair<long long, long long>{0, SB::SB_NEG}));
    assert((SB::query(1, 1, 4, 5, 6) == pair<long long, long long>{0, SB::SB_NEG}));
    assert((SB::query(1, 1, 4, 1, 4) == pair<long long, long long>{10, 4}));
}

static void reg_cat_tree_multitest() {
    long long a1[] = {0, 0, 0, 0, 0, LLONG_MAX, 0, 0};
    CAT::build(a1, 8);
    long long a2[] = {1, 2, 3, 4, 5};
    CAT::build(a2, 5);
    assert(CAT::query(0, 4) == 15);
    assert(CAT::query(3, 4) == 9);
}

static void reg_block_array() {
    long long z[10] = {};
    BLK::init(9, z);
    BLK::add(1, 9, -1);
    assert(BLK::count_less(1, 9, LLONG_MAX) == 9);
    BLK::add(1, 9, 2);
    assert(BLK::count_less(1, 9, LLONG_MIN) == 0);
    long long a[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    BLK::init(9, a);
    assert(BLK::count_less(5, 2, 100) == 0);
    BLK::add(5, 2, 1000);
    assert(BLK::count_less(1, 9, 100) == 9);
}

static void reg_dct_max_n() {
    int n = DCT::DCT_N - 1;
    vector<int> p(n + 1);
    iota(p.begin() + 1, p.end(), 1);
    DCT::build(p.data(), n);
    assert(DCT::count_segs() == 1LL * n * (n + 1) / 2);
}

static void reg_splay_dup_root() {
    SPL::init();
    assert(SPL::kth(1) == INT_MIN && SPL::kth(0) == INT_MIN);
    SPL::insert(5);
    assert(SPL::kth(0) == INT_MIN && SPL::kth(2) == INT_MIN);
    SPL::insert(5);
    SPL::insert(5);
    assert(SPL::cnt[SPL::rt] == 3 && SPL::sz[SPL::rt] == 3);
    SPL::insert(10);
    assert(SPL::sz[SPL::rt] == 4 && SPL::kth(4) == 10 && SPL::rnk(10) == 4);
    RDSU::init(5), RDSU::unite(1, 2), RDSU::rollback(-1);
    assert(RDSU::top == 0 && RDSU::comps == 5);
    HDSU::init(5), HDSU::unite(1, 2), HDSU::rollback(-1);
    assert(HDSU::top == 0 && HDSU::comps == 5);
}

static void reg_leftist_tree() {
    long long a[] = {0, 10, 20, 30};
    LT::init(3, a);
    assert(LT::pop(1) == make_pair(10LL, 1));
    LT::unite(2, 3);
    assert(LT::fa[0] == 0 && LT::find(1) == 0 && LT::find(1) != LT::find(2));
    assert(LT::merge(2, 2) == 2);
    assert(LT::pop(2) == make_pair(20LL, 2));
    assert(LT::pop(3) == make_pair(30LL, 3));
}

static void reg_kd_tree_large_coord() {
    vector<KDPt> pts = {{-1500000000LL, -1500000000LL, 1}, {0, 0, 1}};
    KDT::init(pts);
    long long got = LLONG_MAX;
    KDT::near(KDT::rt, 1500000000LL, 1500000000LL, got);
    assert(got == 4500000000000000000LL);
}

int main() {
    reg_bit_segtree();
    reg_seg_beats();
    reg_cat_tree_multitest();
    reg_block_array();
    reg_dct_max_n();
    reg_splay_dup_root();
    reg_leftist_tree();
    reg_kd_tree_large_coord();
    mt19937 rng(1502);
    // 1. Cartesian Tree
    {
        int a[] = {0, 5, 2, 8, 1, 4, 3, 7, 6}, ls[9], rs[9];
        int rt = build_cartesian_tree(a, 8, ls, rs);
        assert(rt == 4);
        vector<int> in;
        function<void(int)> dfs = [&](int u) {
            if (!u) return;
            if (ls[u]) assert(a[ls[u]] >= a[u]);
            if (rs[u]) assert(a[rs[u]] >= a[u]);
            dfs(ls[u]), in.push_back(u), dfs(rs[u]);
        };
        dfs(rt);
        assert(in == vector<int>({1, 2, 3, 4, 5, 6, 7, 8}));
    }
    // 2. Weighted DSU & Rollback DSU (randomized vs brute graph / snapshots)
    {
        for (int tc = 0; tc < 30; ++tc) {
            int n = 2 + rng() % 12;
            WDSU::init(n);
            vector<vector<pair<int, long long>>> adj(n + 1);
            for (int op = 0; op < 40; ++op) {
                int u = 1 + rng() % n, v = 1 + rng() % n;
                long long w = int(rng() % 21) - 10;
                // BFS in brute graph to see if u and v are connected and their potential diff
                vector<long long> dist(n + 1, 0);
                vector<bool> vis(n + 1, false);
                queue<int> q;
                q.push(v), vis[v] = true;
                while (!q.empty()) {
                    int x = q.front();
                    q.pop();
                    for (auto [y, d] : adj[x])
                        if (!vis[y]) vis[y] = true, dist[y] = dist[x] + d, q.push(y);
                }
                bool exp_ok = !vis[u] || dist[u] == w;
                assert(WDSU::unite(u, v, w) == exp_ok);
                if (exp_ok && !vis[u]) {
                    adj[v].push_back({u, w});
                    adj[u].push_back({v, -w});
                }
                int a = 1 + rng() % n, b = 1 + rng() % n;
                // Check consistency on connected pair
                if (WDSU::find(a) == WDSU::find(b)) {
                    vector<long long> d2(n + 1, 0);
                    vector<bool> v2(n + 1, false);
                    queue<int> q2;
                    q2.push(b), v2[b] = true;
                    while (!q2.empty()) {
                        int x = q2.front();
                        q2.pop();
                        for (auto [y, d] : adj[x])
                            if (!v2[y]) v2[y] = true, d2[y] = d2[x] + d, q2.push(y);
                    }
                    assert(v2[a] && WDSU::d[a] - WDSU::d[b] == d2[a]);
                }
            }
        }
        // Rollback DSU nested checkpoints
        for (int tc = 0; tc < 20; ++tc) {
            int n = 4 + rng() % 12;
            RDSU::init(n);
            HDSU::init(n);
            vector<pair<int, int>> edges;
            vector<pair<int, int>> checkpoints; // (RDSU::top, edges.size())
            for (int op = 0; op < 60; ++op) {
                int act = rng() % 4;
                if (act <= 1) {
                    if (rng() % 2) checkpoints.push_back({RDSU::top, (int)edges.size()});
                    int u = 1 + rng() % n, v = 1 + rng() % n;
                    bool merged = RDSU::unite(u, v);
                    bool by_height = HDSU::unite(u, v);
                    assert(by_height == merged);
                    edges.push_back({u, v});
                } else if (act == 2 && !checkpoints.empty()) {
                    auto [tp, esz] = checkpoints.back();
                    checkpoints.pop_back();
                    RDSU::rollback(tp);
                    HDSU::rollback(tp);
                    edges.resize(esz);
                }
                // Verify comps and connectivity against brute DSU
                vector<int> fa(n + 1);
                iota(fa.begin(), fa.end(), 0);
                function<int(int)> f = [&](int x) { return fa[x] == x ? x : fa[x] = f(fa[x]); };
                int comps = n;
                for (auto [u, v] : edges)
                    if (f(u) != f(v)) fa[f(u)] = f(v), --comps;
                assert(RDSU::comps == comps && HDSU::comps == comps);
                assert(RDSU::top == n - comps && HDSU::top == n - comps);
                vector<int> sz(n + 1), height(n + 1);
                for (int i = 1; i <= n; ++i) {
                    ++sz[f(i)];
                    int u = i, depth = 0;
                    while (HDSU::fa[u] != u) {
                        u = HDSU::fa[u];
                        ++depth;
                        assert(depth < n);
                    }
                    height[u] = max(height[u], depth);
                    assert(f(u) == f(i));
                    assert(f(RDSU::find(i)) == f(i));
                }
                for (int i = 1; i <= n; ++i) {
                    assert(RDSU::sz[RDSU::find(i)] == sz[f(i)]);
                    if (HDSU::fa[i] == i) assert(HDSU::h[i] == height[i]);
                }
                int a = 1 + rng() % n, b = 1 + rng() % n;
                assert((RDSU::find(a) == RDSU::find(b)) == (f(a) == f(b)));
            }
        }
    }
    // 3. Leftist Tree (randomized multi-test vs brute sets)
    {
        for (int tc = 0; tc < 15; ++tc) {
            int n = 2 + rng() % 25;
            vector<long long> vals(n + 1);
            for (int i = 1; i <= n; ++i) vals[i] = int(rng() % 31) - 15;
            LT::init(n, vals.data());
            vector<int> grp(n + 1);
            iota(grp.begin(), grp.end(), 0);
            vector<set<pair<long long, int>>> heaps(n + 1);
            vector<bool> dead(n + 1, false);
            for (int i = 1; i <= n; ++i) heaps[i].insert({vals[i], i});
            for (int op = 0; op < n * 3; ++op) {
                if (rng() % 2 == 0) {
                    int u = 1 + rng() % n, v = 1 + rng() % n;
                    LT::unite(u, v);
                    if (!dead[u] && !dead[v] && grp[u] != grp[v]) {
                        int gu = grp[u], gv = grp[v];
                        for (auto pr : heaps[gv]) heaps[gu].insert(pr), grp[pr.second] = gu;
                        heaps[gv].clear();
                    }
                } else {
                    int u = 1 + rng() % n;
                    auto got = LT::pop(u);
                    if (dead[u]) {
                        assert(got.second == -1);
                    } else {
                        int gu = grp[u];
                        auto exp = *heaps[gu].begin();
                        heaps[gu].erase(heaps[gu].begin());
                        dead[exp.second] = true;
                        assert(got == exp);
                    }
                }
            }
        }
    }
    // 4. Block Array & Cat Tree
    {
        int n = 25;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = int(rng() % 50) - 25;
        BLK::init(n, a.data());
        for (int op = 0; op < 40; ++op) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            long long v = int(rng() % 21) - 10;
            if (op % 2 == 0) {
                BLK::add(l, r, v);
                for (int i = l; i <= r; ++i) a[i] += v;
            } else {
                int cnt = 0;
                for (int i = l; i <= r; ++i) cnt += (a[i] < v);
                assert(BLK::count_less(l, r, v) == cnt);
            }
        }
        vector<long long> b(a.begin() + 1, a.end());
        CAT::build(b.data(), n);
        for (int l = 0; l < n; ++l) {
            long long s = 0;
            for (int r = l; r < n; ++r) {
                s += b[r];
                assert(CAT::query(l, r) == s);
            }
        }
    }
    // 5. SegBeats
    {
        int n = 20;
        vector<long long> a(n + 1), h(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = h[i] = int(rng() % 41) - 20;
        SB::build(1, 1, n, a.data());
        for (int op = 0; op < 100; ++op) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            int tp = rng() % 4;
            if (tp == 0) {
                long long v = int(rng() % 21) - 10;
                SB::upd(1, 1, n, l, r, v, false);
                for (int i = l; i <= r; ++i) a[i] += v, h[i] = max(h[i], a[i]);
            } else if (tp == 1) {
                long long v = int(rng() % 41) - 20;
                SB::upd(1, 1, n, l, r, v, true);
                for (int i = l; i <= r; ++i) a[i] = min(a[i], v);
            } else if (tp == 2) {
                long long s = 0;
                for (int i = l; i <= r; ++i) s += a[i];
                assert(SB::query(1, 1, n, l, r).first == s);
            } else {
                long long mx = LLONG_MIN;
                for (int i = l; i <= r; ++i) mx = max(mx, h[i]);
                assert(SB::query(1, 1, n, l, r).second == mx);
            }
        }
    }
    // 6. Splay
    {
        SPL::init();
        multiset<int> ms;
        for (int op = 0; op < 200; ++op) {
            int x = rng() % 30;
            if (ms.empty() || rng() % 3 != 0) {
                SPL::insert(x), ms.insert(x);
            } else {
                int y = *next(ms.begin(), rng() % ms.size());
                SPL::erase(y), ms.erase(ms.find(y));
            }
            if (!ms.empty()) {
                int k = 1 + rng() % ms.size();
                assert(SPL::kth(k) == *next(ms.begin(), k - 1));
                int rk = 1;
                for (int v : ms) rk += (v < x);
                assert(SPL::rnk(x) == rk);
            }
        }
    }
    // 7. Persistent Trie, DSU, FHQ
    {
        PTR::init();
        vector<int> arr = {0, 3, 10, 5, 25, 2, 8}, rts(arr.size());
        for (int i = 1; i < (int)arr.size(); ++i) rts[i] = PTR::insert(rts[i - 1], arr[i]);
        for (int l = 1; l < (int)arr.size(); ++l)
            for (int r = l; r < (int)arr.size(); ++r) {
                int x = 13, best = 0;
                for (int i = l; i <= r; ++i) best = max(best, arr[i] ^ x);
                assert(PTR::max_xor(rts[l - 1], rts[r], x) == best);
            }
        // Persistent DSU with branching version history vs brute snapshots
        {
            int n = 10;
            vector<int> rts = {PDSU::init(n)};
            vector<vector<int>> snaps(1, vector<int>(n + 1));
            iota(snaps[0].begin(), snaps[0].end(), 0);
            for (int v = 1; v <= 50; ++v) {
                int base = rng() % v;
                int a = 1 + rng() % n, b = 1 + rng() % n;
                rts.push_back(PDSU::unite(rts[base], a, b));
                auto cur = snaps[base];
                int ca = cur[a], cb = cur[b];
                for (int i = 1; i <= n; ++i)
                    if (cur[i] == cb) cur[i] = ca;
                snaps.push_back(cur);
                for (int q = 0; q < 5; ++q) {
                    int ver = rng() % (v + 1), x = 1 + rng() % n, y = 1 + rng() % n;
                    assert(PDSU::same(rts[ver], x, y) == (snaps[ver][x] == snaps[ver][y]));
                }
            }
        }
        // Persistent FHQ with branching version history vs brute multisets
        {
            PFHQ::init();
            vector<int> rts = {0};
            vector<vector<int>> snaps(1);
            for (int v = 1; v <= 80; ++v) {
                int base = rng() % v;
                auto cur = snaps[base];
                if (cur.empty() || rng() % 3 != 0) {
                    int x = int(rng() % 30) - 15;
                    rts.push_back(PFHQ::insert(rts[base], x));
                    cur.push_back(x);
                    sort(cur.begin(), cur.end());
                } else {
                    int idx = rng() % cur.size();
                    int x = cur[idx];
                    rts.push_back(PFHQ::erase(rts[base], x));
                    cur.erase(cur.begin() + idx);
                }
                snaps.push_back(cur);
                int ver = rng() % (v + 1);
                if (!snaps[ver].empty()) {
                    int k = 1 + rng() % snaps[ver].size();
                    assert(PFHQ::kth(rts[ver], k) == snaps[ver][k - 1]);
                }
            }
        }
    }
    // 8. BIT+SegTree & K-D Tree
    {
        int n = 15, V = 20;
        vector<int> a(n + 1);
        BS::init(n, V);
        for (int i = 1; i <= n; ++i) a[i] = 1 + rng() % V, BS::add(i, a[i], 1);
        for (int op = 0; op < 40; ++op) {
            int pos = 1 + rng() % n, nv = 1 + rng() % V;
            BS::add(pos, a[pos], -1), a[pos] = nv, BS::add(pos, a[pos], 1);
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            int k = 1 + rng() % (r - l + 1);
            vector<int> seg(a.begin() + l, a.begin() + r + 1);
            sort(seg.begin(), seg.end());
            assert(BS::kth(l, r, k) == seg[k - 1]);
        }
        vector<KDPt> pts;
        for (int i = 0; i < 30; ++i)
            pts.push_back({int(rng() % 41) - 20, int(rng() % 41) - 20, 1 + int(rng() % 10)});
        KDT::init(pts);
        for (int q = 0; q < 20; ++q) {
            long long xl = int(rng() % 21) - 20, xh = xl + rng() % 25;
            long long yl = int(rng() % 21) - 20, yh = yl + rng() % 25;
            long long s = 0, best = LLONG_MAX;
            for (auto& p : pts) {
                if (xl <= p.x && p.x <= xh && yl <= p.y && p.y <= yh) s += p.w;
                best = min(best, (p.x - xl) * (p.x - xl) + (p.y - yl) * (p.y - yl));
            }
            assert(KDT::rect_sum(KDT::rt, xl, xh, yl, yh) == s);
            long long got = LLONG_MAX;
            KDT::near(KDT::rt, xl, yl, got);
            assert(got == best);
        }
    }
    // 9. LCT (randomized multi-test link/cut/set/findroot/path_xor vs brute DFS forest)
    {
        for (int tc = 0; tc < 5; ++tc) {
            int n = 15;
            LCT::init(n);
            vector<int> val(n + 1, 0);
            vector<set<int>> adj(n + 1);
            for (int i = 1; i <= n; ++i) {
                val[i] = rng() % 1000;
                LCT::set(i, val[i]);
            }
            auto dfs_path = [&](int s, int t) -> pair<bool, int> {
                vector<int> vis(n + 1, 0);
                function<int(int)> dfs = [&](int u) -> int {
                    vis[u] = 1;
                    if (u == t) return val[u];
                    for (int v : adj[u])
                        if (!vis[v]) {
                            int r = dfs(v);
                            if (r != -1) return r ^ val[u];
                        }
                    return -1;
                };
                int r = dfs(s);
                return {r != -1, r};
            };
            for (int op = 0; op < 300; ++op) {
                int tp = rng() % 5;
                int u = 1 + rng() % n, v = 1 + rng() % n;
                if (tp == 0) { // link
                    bool same = dfs_path(u, v).first;
                    assert(LCT::link(u, v) == !same);
                    if (!same) adj[u].insert(v), adj[v].insert(u);
                } else if (tp == 1) { // cut
                    bool has_edge = adj[u].count(v) > 0;
                    assert(LCT::cut(u, v) == has_edge);
                    if (has_edge) adj[u].erase(v), adj[v].erase(u);
                } else if (tp == 2) { // set
                    int nv = rng() % 1000;
                    val[u] = nv;
                    LCT::set(u, nv);
                } else if (tp == 3) { // findroot connectivity
                    assert((LCT::findroot(u) == LCT::findroot(v)) == dfs_path(u, v).first);
                } else { // path_xor
                    auto [ok, px] = dfs_path(u, v);
                    if (ok) assert(LCT::path_xor(u, v) == px);
                }
            }
        }
    }
    // 10. Divide-Combine Tree
    {
        for (int tc = 0; tc < 30; ++tc) {
            int n = 1 + rng() % 10;
            vector<int> p(n + 1);
            iota(p.begin() + 1, p.end(), 1);
            shuffle(p.begin() + 1, p.end(), rng);
            DCT::build(p.data(), n);
            long long brute = 0;
            for (int l = 1; l <= n; ++l) {
                int mn = p[l], mx = p[l];
                for (int r = l; r <= n; ++r) {
                    mn = min(mn, p[r]), mx = max(mx, p[r]);
                    if (mx - mn == r - l) ++brute;
                }
            }
            assert(DCT::count_segs() == brute);
        }
    }
}
