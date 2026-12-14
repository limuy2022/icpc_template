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

        // 5. Main-Lorentz vs brute squares
        auto got = main_lorentz(s);
        vector<pair<int, int>> exp;
        for (int l = 0; l < (int)s.size(); ++l)
            for (int len = 1; l + 2 * len <= (int)s.size(); ++len)
                if (s.substr(l, len) == s.substr(l + len, len)) exp.push_back({l, len});
        assert(got == exp);
    }
    assert(lyndon_duval("").empty());
    assert(main_lorentz("").empty());
}
