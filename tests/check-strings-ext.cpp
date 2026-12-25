#include <cassert>
#include "templates/03-strings/general-sam.cpp"
#include "templates/03-strings/suffix-tree.cpp"
#include "templates/03-strings/seq-automaton.cpp"
#include "templates/03-strings/lyndon-duval.cpp"
#include "templates/03-strings/main-lorentz.cpp"

bool is_lyndon(const string& s) {
    for (int i = 1; i < (int)s.size(); ++i)
        if (s.substr(i) <= s) return false;
    return true;
}

int main() {
    // 回归测试：未调 init() 直接使用 GSAM / STree 不应自环或死循环
    GSAM::insert_trie("a");
    GSAM::build();
    assert(GSAM::distinct_substrings() == 1);
    STree::extend('a');
    assert(STree::distinct_substrings() == 1);
    STree::init();
    for (char c : string("abac")) STree::extend(c);
    assert(STree::link[1] == 1 && STree::s[1] == 'a' && STree::l[STree::ch[1]['a']] == 1);

    mt19937 rng(3002);
    // Edge cases: single char, all same char, alternating
    vector<string> fixed_cases = {"a", "aaaaa", "ababab", "abacaba", "abaabaab", "bbbaaa"};
    for (int tc = 0; tc < 120; ++tc) {
        string s;
        if (tc < (int)fixed_cases.size()) {
            s = fixed_cases[tc];
        } else {
            int n = 1 + rng() % 14, alpha = 1 + rng() % 4;
            s.resize(n);
            for (char& c : s) c = char('a' + rng() % alpha);
        }
        // 1. Suffix Tree (Ukkonen) vs brute distinct substrings
        STree::init();
        for (char c : s) STree::extend(c);
        set<string> subs;
        for (int i = 0; i < (int)s.size(); ++i)
            for (int j = 1; i + j <= (int)s.size(); ++j) subs.insert(s.substr(i, j));
        assert(STree::distinct_substrings() == (long long)subs.size());

        // 2. General SAM with 1..4 random strings vs brute
        int k = 1 + rng() % 4;
        GSAM::init();
        set<string> msubs;
        for (int j = 0; j < k; ++j) {
            string t;
            if (j == 0) t = s;
            else {
                int len = rng() % 10;
                t.resize(len);
                for (char& c : t) c = char('a' + rng() % 3);
            }
            GSAM::insert_trie(t);
            for (int i = 0; i < (int)t.size(); ++i)
                for (int l = 1; i + l <= (int)t.size(); ++l) msubs.insert(t.substr(i, l));
        }
        GSAM::build();
        assert(GSAM::distinct_substrings() == (long long)msubs.size());

        // 3. Sequence Automaton vs brute (for |s| <= 12)
        if (s.size() <= 12) {
            SEQA::build(s);
            set<string> seqs;
            for (int m = 1; m < (1 << s.size()); ++m) {
                string t;
                for (int i = 0; i < (int)s.size(); ++i)
                    if (m >> i & 1) t += s[i];
                seqs.insert(t);
            }
            assert(SEQA::count_distinct(1000000007) == (long long)seqs.size());
            for (int q = 0; q < 10; ++q) {
                string pat(1 + rng() % 5, 'a');
                for (char& c : pat) c = char('a' + rng() % 4);
                assert(SEQA::is_subseq(pat) == (seqs.count(pat) > 0));
            }
        }

        // 4. Lyndon Duval: verify concatenation, Lyndon property, non-increasing order
        auto fac = lyndon_duval(s);
        string recon, prev_f;
        for (auto [l, r] : fac) {
            string cur = s.substr(l, r - l + 1);
            assert(is_lyndon(cur));
            if (!prev_f.empty()) assert(prev_f >= cur);
            prev_f = cur, recon += cur;
        }
        assert(recon == s);

        // 5. Main-Lorentz vs brute squares（校验压缩区间展开无重复且与暴力完全一致）
        auto runs = main_lorentz(s);
        vector<pair<int, int>> got, exp;
        for (auto [ql, qr, len] : runs) {
            assert(ql <= qr);
            for (int p = ql; p <= qr; ++p) got.push_back({p, len});
        }
        sort(got.begin(), got.end());
        assert(adjacent_find(got.begin(), got.end()) == got.end());
        for (int l = 0; l < (int)s.size(); ++l)
            for (int len = 1; l + 2 * len <= (int)s.size(); ++len)
                if (s.substr(l, len) == s.substr(l + len, len)) exp.push_back({l, len});
        assert(got == exp);
    }
    assert(lyndon_duval("").empty());
    assert((lyndon_duval(string("\x80" "a")) == vector<pair<int, int>>{{0, 0}, {1, 1}}));
    assert(main_lorentz("").empty());
    // 回归测试：全同串 O(n log n) 压缩区间输出，不退化到 O(n^2)
    auto big_runs = main_lorentz(string(50000, 'a'));
    long long total_sq = 0;
    for (auto [ql, qr, len] : big_runs) total_sq += qr - ql + 1;
    assert(total_sq == 625000000LL && big_runs.size() < 1000000);
}
