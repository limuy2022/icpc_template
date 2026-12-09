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
        fhq_init();
        int n = tc == 0 ? 0 : (tc == 1 ? 1 : (int)(rng() % 60 + 1));
        vector<int> a(n + 1), ref(n);
        for (int i = 1; i <= n; ++i) a[i] = ref[i - 1] = (int)(rng() % 200) - 100;
        fhq_root = fhq_build(a.data(), n);
        assert(fhq_sz[fhq_root] == n);

        // 空区间翻转不污染 0 号节点
        fhq_reverse(3, 1);
        assert(!fhq_rev[0]);

        for (int op = 0; op < 60; ++op) {
            if (ref.empty()) break;
            int m = (int)ref.size();
            int t = (int)(rng() % 3);
            if (t == 0) {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                fhq_reverse(l, r);
                reverse(ref.begin() + l - 1, ref.begin() + r);
            } else if (t == 1) {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                int rem = m - (r - l + 1);
                int p = (int)(rng() % (rem + 1));
                fhq_move(l, r, p);
                vector<int> seg(ref.begin() + l - 1, ref.begin() + r);
                ref.erase(ref.begin() + l - 1, ref.begin() + r);
                ref.insert(ref.begin() + p, seg.begin(), seg.end());
            } else {
                // 测试区间删除回收 + 重新插入不增加 fhq_tot
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                int len = r - l + 1;
                int tot_before = fhq_tot;
                int x, y, z;
                fhq_split(fhq_root, r, x, z);
                fhq_split(x, l - 1, x, y);
                fhq_recycle(y);
                fhq_root = fhq_merge(x, z);
                ref.erase(ref.begin() + l - 1, ref.begin() + r);
                for (int i = 0; i < len; ++i) {
                    int v = (int)(rng() % 200) - 100;
                    fhq_root = fhq_merge(fhq_root, fhq_node(v));
                    ref.push_back(v);
                }
                assert(fhq_tot == tot_before);
            }
        }
        vector<int> out;
        auto dfs = [&](auto&& self, int u) -> void {
            if (!u) return;
            fhq_pushdown(u);
            self(self, fhq_ls[u]);
            out.push_back(fhq_val[u]);
            self(self, fhq_rs[u]);
        };
        dfs(dfs, fhq_root);
        assert(out == ref);
    }
}

static void test_fhq_val(mt19937& rng) {
    for (int tc = 0; tc < 30; ++tc) {
        fv_init();
        int rt = 0;
        vector<int> ref;
        for (int op = 0; op < 120; ++op) {
            int t = (int)(rng() % 6);
            int v = (int)(rng() % 25) - 12;
            if (t <= 1) {
                fv_insert(rt, v);
                ref.insert(lower_bound(ref.begin(), ref.end(), v), v);
            } else if (t == 2) {
                fv_erase(rt, v);
                auto it = lower_bound(ref.begin(), ref.end(), v);
                if (it != ref.end() && *it == v) ref.erase(it);
            } else if (t == 3) {
                int expect = (int)(lower_bound(ref.begin(), ref.end(), v) - ref.begin()) + 1;
                assert(fv_rank(rt, v) == expect);
            } else if (t == 4 && !ref.empty()) {
                int k = (int)(rng() % ref.size()) + 1;
                assert(fv_kth(rt, k) == ref[k - 1]);
            } else {
                auto it_pre = lower_bound(ref.begin(), ref.end(), v);
                int expect_pre = it_pre == ref.begin() ? INT_MIN : *prev(it_pre);
                assert(fv_pre(rt, v) == expect_pre);
                auto it_nxt = upper_bound(ref.begin(), ref.end(), v);
                int expect_nxt = it_nxt == ref.end() ? INT_MAX : *it_nxt;
                assert(fv_nxt(rt, v) == expect_nxt);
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
                fv_insert(roots[i], v);
                all.push_back(v);
            }
        }
        int merged = 0;
        for (int r : roots) merged = fv_merge_overlap(merged, r);
        sort(all.begin(), all.end());
        assert(fv_sz[merged] == (int)all.size());
        for (int i = 1; i <= (int)all.size(); ++i) assert(fv_kth(merged, i) == all[i - 1]);
    }
}

static void test_fhq_pos(mt19937& rng) {
    for (int tc = 0; tc < 30; ++tc) {
        fp_init();
        int n = tc == 0 ? 1 : (int)(rng() % 50 + 1);
        vector<int> id(n + 1), ref(n);
        for (int i = 1; i <= n; ++i) {
            id[i] = fp_node(i);
            fp_root = fp_merge(fp_root, id[i]);
            ref[i - 1] = i;
        }
        for (int op = 0; op < 80; ++op) {
            int t = (int)(rng() % 2);
            int l = (int)(rng() % n) + 1, r = (int)(rng() % n) + 1;
            if (l > r) swap(l, r);
            if (t == 0) {
                fp_reverse(l, r);
                reverse(ref.begin() + l - 1, ref.begin() + r);
            } else {
                int rem = n - (r - l + 1);
                int p = (int)(rng() % (rem + 1));
                int a, b, c, d;
                fp_split(fp_root, r, a, c);
                fp_split(a, l - 1, a, b);
                fp_split(fp_merge(a, c), p, a, d);
                fp_root = fp_merge(fp_merge(a, b), d);
                vector<int> seg(ref.begin() + l - 1, ref.begin() + r);
                ref.erase(ref.begin() + l - 1, ref.begin() + r);
                ref.insert(ref.begin() + p, seg.begin(), seg.end());
            }
            for (int i = 0; i < n; ++i) assert(fp_pos(id[ref[i]]) == i + 1);
        }
    }
}

static void test_persistent_fhq(mt19937& rng) {
    for (int tc = 0; tc < 20; ++tc) {
        pfhq_init();
        vector<int> rts = {0};
        vector<vector<int>> snaps = {{}};
        for (int op = 0; op < 80; ++op) {
            int base = (int)(rng() % rts.size());
            int t = (int)(rng() % 5);
            int v = (int)(rng() % 20) - 10;
            if (t <= 1) {
                rts.push_back(pfhq_insert(rts[base], v));
                auto s = snaps[base];
                s.insert(lower_bound(s.begin(), s.end(), v), v);
                snaps.push_back(move(s));
            } else if (t == 2) {
                rts.push_back(pfhq_erase(rts[base], v));
                auto s = snaps[base];
                auto it = lower_bound(s.begin(), s.end(), v);
                if (it != s.end() && *it == v) s.erase(it);
                snaps.push_back(move(s));
            } else {
                // 只读查询必须零克隆（不增加 pfhq_tot）
                int tot_before = pfhq_tot;
                const auto& s = snaps[base];
                int expect_rk = (int)(lower_bound(s.begin(), s.end(), v) - s.begin()) + 1;
                assert(pfhq_rank(rts[base], v) == expect_rk);
                auto it_pre = lower_bound(s.begin(), s.end(), v);
                int expect_pre = it_pre == s.begin() ? INT_MIN : *prev(it_pre);
                assert(pfhq_pre(rts[base], v) == expect_pre);
                auto it_nxt = upper_bound(s.begin(), s.end(), v);
                int expect_nxt = it_nxt == s.end() ? INT_MAX : *it_nxt;
                assert(pfhq_nxt(rts[base], v) == expect_nxt);
                if (!s.empty()) {
                    int k = (int)(rng() % s.size()) + 1;
                    assert(pfhq_kth(rts[base], k) == s[k - 1]);
                }
                assert(pfhq_tot == tot_before);
            }
        }
    }
}

static void test_persistent_rope(mt19937& rng) {
    for (int tc = 0; tc < 20; ++tc) {
        prp_init();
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
                rts.push_back(prp_insert(rts[base], p, v));
                auto s = cur;
                s.insert(s.begin() + p, v);
                snaps.push_back(move(s));
            } else if (t == 1) {
                int p = (int)(rng() % m) + 1;
                rts.push_back(prp_erase(rts[base], p));
                auto s = cur;
                s.erase(s.begin() + p - 1);
                snaps.push_back(move(s));
            } else if (t == 2) {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                rts.push_back(prp_reverse(rts[base], l, r));
                auto s = cur;
                reverse(s.begin() + l - 1, s.begin() + r);
                snaps.push_back(move(s));
            } else if (t == 3 && m <= 200) {
                // 区间自我复制粘贴（DAG 共享子树）
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                int p = (int)(rng() % (m + 1));
                int a, b, c, x, y;
                prp_split(rts[base], r, a, c);
                prp_split(a, l - 1, a, b);
                prp_split(rts[base], p, x, y);
                rts.push_back(prp_merge(prp_merge(x, b), y));
                auto s = cur;
                vector<int> seg(cur.begin() + l - 1, cur.begin() + r);
                s.insert(s.begin() + p, seg.begin(), seg.end());
                snaps.push_back(move(s));
            } else {
                int l = (int)(rng() % m) + 1, r = (int)(rng() % m) + 1;
                if (l > r) swap(l, r);
                ll expect = 0;
                for (int i = l - 1; i < r; ++i) expect += cur[i];
                assert(prp_query(rts[base], l, r) == expect);
            }
        }
        // 最后逐一验证全部历史版本没有被任何操作污染
        for (int v = 0; v < (int)rts.size(); ++v) {
            vector<int> out;
            auto dfs = [&](auto&& self, int u, bool rev) -> void {
                if (!u) return;
                int L = prp_ls[u], R = prp_rs[u];
                if (rev) swap(L, R);
                self(self, L, rev ^ prp_rev[u]);
                out.push_back(prp_val[u]);
                self(self, R, rev ^ prp_rev[u]);
            };
            dfs(dfs, rts[v], false);
            assert(out == snaps[v]);
        }
    }
}

int main() {
    mt19937 rng(20261209);
    test_fhq_treap(rng);
    test_fhq_val(rng);
    test_fhq_pos(rng);
    test_persistent_fhq(rng);
    test_persistent_rope(rng);
    return 0;
}
