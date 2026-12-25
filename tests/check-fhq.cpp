#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#include "templates/05-number-theory/modular-arithmetic.cpp"
#include "templates/15-data-structures/fhq-pos.cpp"
#include "templates/15-data-structures/fhq-treap.cpp"
#include "templates/15-data-structures/fhq-val.cpp"
#include "templates/15-data-structures/persistent-fhq.cpp"
#include "templates/15-data-structures/persistent-rope.cpp"

static void test_fhq_treap(mt19937& rng) {
    for (int tc = 0; tc < 40; ++tc) {
        FHQ::init();
        int n = tc == 0 ? 0 : (tc == 1 ? 1 : (int)(rng() % 60 + 1));
        vector<int> a(n + 1), ref(n);
        for (int i = 1; i <= n; ++i) a[i] = ref[i - 1] = (int)(rng() % 200) - 100;
        FHQ::root = FHQ::build(a.data(), n);
        assert(FHQ::sz[FHQ::root] == n);

        // 空区间翻转不污染 0 号节点
        FHQ::flip_range(3, 1);
        assert(!FHQ::rev[0]);

        for (int op = 0; op < 60; ++op) {
            if (ref.empty()) break;
            int m = (int)ref.size();
            int t = (int)(rng() % 3);
            if (t == 0) {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                FHQ::flip_range(l, r);
                reverse(ref.begin() + l - 1, ref.begin() + r);
            } else if (t == 1) {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                int rem = m - (r - l + 1);
                int p = (int)(rng() % (rem + 1));
                FHQ::move(l, r, p);
                vector<int> seg(ref.begin() + l - 1, ref.begin() + r);
                ref.erase(ref.begin() + l - 1, ref.begin() + r);
                ref.insert(ref.begin() + p, seg.begin(), seg.end());
            } else {
                // 测试区间删除回收 + 重新插入不增加 FHQ::tot
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                int len = r - l + 1;
                int tot_before = FHQ::tot;
                int x, y, z;
                FHQ::split(FHQ::root, r, x, z);
                FHQ::split(x, l - 1, x, y);
                FHQ::recycle(y);
                FHQ::root = FHQ::merge(x, z);
                ref.erase(ref.begin() + l - 1, ref.begin() + r);
                for (int i = 0; i < len; ++i) {
                    int v = (int)(rng() % 200) - 100;
                    FHQ::root = FHQ::merge(FHQ::root, FHQ::node(v));
                    ref.push_back(v);
                }
                assert(FHQ::tot == tot_before);
            }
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
        assert(out == ref);
    }
}

static void test_fhq_val(mt19937& rng) {
    for (int tc = 0; tc < 30; ++tc) {
        FV::init();
        int rt = 0;
        vector<int> ref;
        for (int op = 0; op < 120; ++op) {
            int t = (int)(rng() % 6);
            int v = (int)(rng() % 25) - 12;
            if (t <= 1) {
                FV::insert(rt, v);
                ref.insert(lower_bound(ref.begin(), ref.end(), v), v);
            } else if (t == 2) {
                FV::erase(rt, v);
                auto it = lower_bound(ref.begin(), ref.end(), v);
                if (it != ref.end() && *it == v) ref.erase(it);
            } else if (t == 3) {
                int expect = (int)(lower_bound(ref.begin(), ref.end(), v) - ref.begin()) + 1;
                assert(FV::rnk(rt, v) == expect);
            } else if (t == 4 && !ref.empty()) {
                int k = (int)(rng() % ref.size()) + 1;
                assert(FV::kth(rt, k) == ref[k - 1]);
            } else {
                auto it_pre = lower_bound(ref.begin(), ref.end(), v);
                int expect_pre = it_pre == ref.begin() ? INT_MIN : *prev(it_pre);
                assert(FV::pre(rt, v) == expect_pre);
                auto it_nxt = upper_bound(ref.begin(), ref.end(), v);
                int expect_nxt = it_nxt == ref.end() ? INT_MAX : *it_nxt;
                assert(FV::nxt(rt, v) == expect_nxt);
            }
        }
        // 测试多棵值域高度重叠的树连续合并
        int k_trees = (int)(rng() % 6) + 2;
        vector<int> roots(k_trees, 0);
        vector<int> all;
        for (int i = 0; i < k_trees; ++i) {
            int sz = (int)(rng() % 40);
            for (int j = 0; j < sz; ++j) {
                int v = (int)(rng() % 15) - 7;
                FV::insert(roots[i], v);
                all.push_back(v);
            }
        }
        int merged = 0;
        for (int r : roots) merged = FV::merge_overlap(merged, r);
        sort(all.begin(), all.end());
        assert(FV::sz[merged] == (int)all.size());
        for (int i = 1; i <= (int)all.size(); ++i) assert(FV::kth(merged, i) == all[i - 1]);
    }
}

static void test_fhq_pos(mt19937& rng) {
    for (int tc = 0; tc < 30; ++tc) {
        FP::init();
        int n = tc == 0 ? 1 : (int)(rng() % 50 + 1);
        vector<int> id(n + 1), ref(n);
        for (int i = 1; i <= n; ++i) {
            id[i] = FP::node(i);
            FP::root = FP::merge(FP::root, id[i]);
            ref[i - 1] = i;
        }
        for (int op = 0; op < 80; ++op) {
            int t = (int)(rng() % 2);
            int l = (int)(rng() % n) + 1, r = (int)(rng() % n) + 1;
            if (l > r) swap(l, r);
            if (t == 0) {
                FP::flip_range(l, r);
                reverse(ref.begin() + l - 1, ref.begin() + r);
            } else {
                int rem = n - (r - l + 1);
                int p = (int)(rng() % (rem + 1));
                int a, b, c, d;
                FP::split(FP::root, r, a, c);
                FP::split(a, l - 1, a, b);
                FP::split(FP::merge(a, c), p, a, d);
                FP::root = FP::merge(FP::merge(a, b), d);
                vector<int> seg(ref.begin() + l - 1, ref.begin() + r);
                ref.erase(ref.begin() + l - 1, ref.begin() + r);
                ref.insert(ref.begin() + p, seg.begin(), seg.end());
            }
            for (int i = 0; i < n; ++i) assert(FP::pos(id[ref[i]]) == i + 1);
        }
    }
}

static void test_persistent_fhq(mt19937& rng) {
    for (int tc = 0; tc < 20; ++tc) {
        PFHQ::init();
        vector<int> rts = {0};
        vector<vector<int>> snaps = {{}};
        for (int op = 0; op < 80; ++op) {
            int base = (int)(rng() % rts.size());
            int t = (int)(rng() % 5);
            int v = (int)(rng() % 20) - 10;
            if (t <= 1) {
                rts.push_back(PFHQ::insert(rts[base], v));
                auto s = snaps[base];
                s.insert(lower_bound(s.begin(), s.end(), v), v);
                snaps.push_back(move(s));
            } else if (t == 2) {
                rts.push_back(PFHQ::erase(rts[base], v));
                auto s = snaps[base];
                auto it = lower_bound(s.begin(), s.end(), v);
                if (it != s.end() && *it == v) s.erase(it);
                snaps.push_back(move(s));
            } else {
                // 只读查询必须零克隆（不增加 PFHQ::tot）
                int tot_before = PFHQ::tot;
                const auto& s = snaps[base];
                int expect_rk = (int)(lower_bound(s.begin(), s.end(), v) - s.begin()) + 1;
                assert(PFHQ::rnk(rts[base], v) == expect_rk);
                auto it_pre = lower_bound(s.begin(), s.end(), v);
                int expect_pre = it_pre == s.begin() ? INT_MIN : *prev(it_pre);
                assert(PFHQ::pre(rts[base], v) == expect_pre);
                auto it_nxt = upper_bound(s.begin(), s.end(), v);
                int expect_nxt = it_nxt == s.end() ? INT_MAX : *it_nxt;
                assert(PFHQ::nxt(rts[base], v) == expect_nxt);
                if (!s.empty()) {
                    int k = (int)(rng() % s.size()) + 1;
                    assert(PFHQ::kth(rts[base], k) == s[k - 1]);
                }
                assert(PFHQ::tot == tot_before);
            }
        }
    }
}

static void test_persistent_rope(mt19937& rng) {
    for (int tc = 0; tc < 20; ++tc) {
        PRP::init();
        vector<int> rts = {0};
        vector<vector<int>> snaps = {{}};
        for (int op = 0; op < 80; ++op) {
            int base = (int)(rng() % rts.size());
            const auto& cur = snaps[base];
            int m = (int)cur.size();
            int t = m == 0 ? 0 : (int)(rng() % 5);
            if (t == 0) {
                int p = (int)(rng() % (m + 1));
                int v = (int)(rng() % 200) - 100;
                rts.push_back(PRP::insert(rts[base], p, v));
                auto s = cur;
                s.insert(s.begin() + p, v);
                snaps.push_back(move(s));
            } else if (t == 1) {
                int p = (int)(rng() % m) + 1;
                rts.push_back(PRP::erase(rts[base], p));
                auto s = cur;
                s.erase(s.begin() + p - 1);
                snaps.push_back(move(s));
            } else if (t == 2) {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                rts.push_back(PRP::flip_range(rts[base], l, r));
                auto s = cur;
                reverse(s.begin() + l - 1, s.begin() + r);
                snaps.push_back(move(s));
            } else if (t == 3 && m <= 200) {
                // 区间自我复制粘贴（DAG 共享子树）
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                int p = (int)(rng() % (m + 1));
                int a, b, c, x, y;
                PRP::split(rts[base], r, a, c);
                PRP::split(a, l - 1, a, b);
                PRP::split(rts[base], p, x, y);
                rts.push_back(PRP::merge(PRP::merge(x, b), y));
                auto s = cur;
                vector<int> seg(cur.begin() + l - 1, cur.begin() + r);
                s.insert(s.begin() + p, seg.begin(), seg.end());
                snaps.push_back(move(s));
            } else {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                ll expect = 0;
                for (int i = l - 1; i < r; ++i) expect += cur[i];
                assert(PRP::query(rts[base], l, r) == expect);
            }
        }
        // 最后逐一验证全部历史版本没有被任何操作污染
        for (int v = 0; v < (int)rts.size(); ++v) {
            vector<int> out;
            auto dfs = [&](auto&& self, int u, bool rev) -> void {
                if (!u) return;
                int L = PRP::ls[u], R = PRP::rs[u];
                if (rev) swap(L, R);
                self(self, L, rev ^ PRP::rev[u]);
                out.push_back(PRP::val[u]);
                self(self, R, rev ^ PRP::rev[u]);
            };
            dfs(dfs, rts[v], false);
            assert(out == snaps[v]);
        }
    }
}

static void reg_fhq_val_int_min() {
    FV::init();
    int rt = 0;
    FV::insert(rt, INT_MIN);
    FV::insert(rt, INT_MIN);
    FV::insert(rt, 0);
    FV::insert(rt, INT_MAX);
    FV::erase(rt, INT_MIN);
    assert(FV::sz[rt] == 3 && FV::kth(rt, 1) == INT_MIN && FV::kth(rt, 2) == 0);
    FV::erase(rt, INT_MIN);
    assert(FV::sz[rt] == 2 && FV::kth(rt, 1) == 0 && FV::kth(rt, 2) == INT_MAX);
}

static void reg_persistent_fhq_int_min() {
    PFHQ::init();
    int r1 = PFHQ::insert(0, INT_MIN);
    int r2 = PFHQ::insert(r1, 0);
    int r3 = PFHQ::insert(r2, INT_MAX);
    int r4 = PFHQ::erase(r3, INT_MIN);
    assert(PFHQ::sz[r4] == 2 && PFHQ::kth(r4, 1) == 0 && PFHQ::kth(r4, 2) == INT_MAX);
    assert(PFHQ::sz[r3] == 3 && PFHQ::kth(r3, 1) == INT_MIN);
}

static void reg_persistent_rope_doubling() {
    PRP::init();
    int rt = PRP::node(1);
    for (int i = 0; i < 35; ++i) rt = PRP::merge(rt, rt);
    assert(PRP::sz[rt] == (1LL << 35));
    assert(PRP::query(rt, (1LL << 34) - 2, (1LL << 34) + 2) == 5);
    assert(PRP::query(rt, 1, 1LL << 35) == (1LL << 35));
}

int main() {
    reg_fhq_val_int_min();
    reg_persistent_fhq_int_min();
    reg_persistent_rope_doubling();
    mt19937 rng(20261209);
    test_fhq_treap(rng);
    test_fhq_val(rng);
    test_fhq_pos(rng);
    test_persistent_fhq(rng);
    test_persistent_rope(rng);
    return 0;
}
