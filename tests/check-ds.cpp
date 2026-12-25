#include <cassert>
#include "templates/15-data-structures/sparse-table.cpp"
#include "templates/15-data-structures/fenwick.cpp"
#include "templates/15-data-structures/persistent-segtree.cpp"
#include "templates/15-data-structures/li-chao.cpp"
using LC::Line;
#include "templates/15-data-structures/fhq-treap.cpp"
#include "templates/17-offline-misc/mo-algorithm.cpp"
#include "templates/15-data-structures/segtree-merge-split.cpp"

static void reg_li_chao_empty_disjoint() {
    LC::init(4);
    LC::insert(1, 1, 4, 1, 4, {2, 1});
    LC::insert(1, 1, 4, 1, 0, {100, 100});
    LC::insert(1, 1, 4, 10, 12, {100, 100});
    LC::insert(1, 1, 4, -5, 0, {100, 100});
    for (int x = 1; x <= 4; ++x) assert(LC::query(1, 1, 4, x) == 2LL * x + 1);
}

static void reg_li_chao_init_bound() {
    LC::init(LC::LC_N);
    LC::insert(1, 1, LC::LC_N, 1, LC::LC_N, {3, -5});
    assert(LC::query(1, 1, LC::LC_N, LC::LC_N) == 3LL * LC::LC_N - 5);
}

int main() {
    reg_li_chao_empty_disjoint();
    reg_li_chao_init_bound();
    mt19937 rng(1501);
    for (int tc = 0; tc < 120; ++tc) {
        int n = 1 + rng() % 40;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = int(rng() % 200) - 100;

        // 1. Sparse Table vs brute min
        RMQ::build(a.data(), n);
        for (int l = 1; l <= n; ++l) {
            int mn = INT_MAX;
            for (int r = l; r <= n; ++r) {
                mn = min(mn, a[r]);
                assert(RMQ::query(l, r) == mn);
            }
        }

        // 2. Fenwick Tree + BIT::kth vs brute
        BIT::init(n);
        vector<long long> w(n + 1);
        long long total = 0;
        for (int op = 0; op < 60; ++op) {
            int idx = 1 + rng() % n, add = rng() % 10;
            w[idx] += add, total += add;
            BIT::add(idx, add);
            int q = 1 + rng() % n;
            long long s = 0;
            for (int i = 1; i <= q; ++i) s += w[i];
            assert(BIT::sum(q) == s);
            if (total > 0) {
                long long k = 1 + rng() % total;
                long long acc = 0;
                int exp_pos = 1;
                while (exp_pos <= n && acc + w[exp_pos] < k) acc += w[exp_pos++];
                assert(BIT::kth(k) == exp_pos);
            }
        }

        // 3. Persistent Segment Tree (k-th smallest) vs sorted slice
        vector<int> vals(a.begin() + 1, a.end());
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int M = (int)vals.size();
        PST::init();
        for (int i = 1; i <= n; ++i) {
            int rk = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
            PST::rt[i] = PST::update(PST::rt[i - 1], 1, M, rk);
        }
        for (int q = 0; q < 25; ++q) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            int k = 1 + rng() % (r - l + 1);
            vector<int> seg(a.begin() + l, a.begin() + r + 1);
            sort(seg.begin(), seg.end());
            int got = vals[PST::kth(PST::rt[l - 1], PST::rt[r], 1, M, k) - 1];
            assert(got == seg[k - 1]);
        }

        // 4. Li Chao Segment Tree vs brute max over segments
        LC::init(n);
        vector<long long> best(n + 1, LLONG_MIN);
        for (int op = 0; op < 25; ++op) {
            int ql = 1 + rng() % n, qr = 1 + rng() % n;
            if (ql > qr) swap(ql, qr);
            Line ln{int(rng() % 41) - 20, int(rng() % 201) - 100};
            LC::insert(1, 1, n, ql, qr, ln);
            for (int x = ql; x <= qr; ++x) best[x] = max(best[x], ln.eval(x));
            for (int x = 1; x <= n; ++x) assert(LC::query(1, 1, n, x) == best[x]);
        }

        // 5. FHQ Treap range reverse vs std::reverse
        FHQ::init();
        vector<int> seq(n);
        for (int i = 0; i < n; ++i) {
            seq[i] = i + 1;
            FHQ::root = FHQ::merge(FHQ::root, FHQ::node(i + 1));
        }
        for (int op = 0; op < 20; ++op) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            FHQ::flip_range(l, r);
            reverse(seq.begin() + l - 1, seq.begin() + r);
        }
        vector<int> out;
        auto dfs = [&](auto&& self, int u) -> void {
            if (!u) return;
            FHQ::pushdown(u);
            self(self, FHQ::ls[u]);
            out.push_back(FHQ::val[u]);
            self(self, FHQ::rs[u]);
        };
        dfs(dfs, FHQ::root);
        assert(out == seq);

        // 6. Mo's algorithm vs set distinct count
        vector<int> col(n + 1);
        for (int i = 1; i <= n; ++i) col[i] = rng() % 15;
        vector<MoQuery> qs;
        for (int q = 0; q < 30; ++q) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            qs.push_back({l, r, q});
        }
        auto mo_ans = mo_distinct(col, qs, 15);
        for (auto [l, r, id] : qs) {
            set<int> s(col.begin() + l, col.begin() + r + 1);
            assert(mo_ans[id] == (int)s.size());
        }

        // 7. Segment tree merge & split (kth + range) vs multiset
        SGT::init();
        const int V = 20;
        int rt1 = 0, rt2 = 0;
        multiset<int> m1, m2;
        for (int i = 0; i < 15; ++i) {
            int x = 1 + rng() % V;
            SGT::add(rt1, 1, V, x, 1), m1.insert(x);
            int y = 1 + rng() % V;
            SGT::add(rt2, 1, V, y, 1), m2.insert(y);
        }
        rt1 = SGT::merge(rt1, rt2, 1, V);
        m1.insert(m2.begin(), m2.end());
        assert(SGT::sum[rt1] == (long long)m1.size());
        // Split by kth
        int k = rng() % (m1.size() + 1), right_rt = 0;
        SGT::split_kth(rt1, right_rt, k);
        vector<int> all_v(m1.begin(), m1.end());
        assert(SGT::sum[rt1] == k && SGT::sum[right_rt] == (long long)all_v.size() - k);
        for (int i = 1; i <= k; ++i) assert(SGT::kth(rt1, 1, V, i) == all_v[i - 1]);
        for (int i = 1; i <= (int)all_v.size() - k; ++i)
            assert(SGT::kth(right_rt, 1, V, i) == all_v[k + i - 1]);
        // Merge back, then split by value range [ql, qr]
        rt1 = SGT::merge(rt1, right_rt, 1, V);
        int ql = 1 + rng() % V, qr = 1 + rng() % V;
        if (ql > qr) swap(ql, qr);
        int mid_rt = 0;
        SGT::split_range(rt1, mid_rt, 1, V, ql, qr);
        vector<int> keep, taken;
        for (int x : all_v) (ql <= x && x <= qr ? taken : keep).push_back(x);
        assert(SGT::sum[rt1] == (long long)keep.size() &&
               SGT::sum[mid_rt] == (long long)taken.size());
        for (int i = 1; i <= (int)keep.size(); ++i)
            assert(SGT::kth(rt1, 1, V, i) == keep[i - 1]);
        for (int i = 1; i <= (int)taken.size(); ++i)
            assert(SGT::kth(mid_rt, 1, V, i) == taken[i - 1]);
    }
}
