#include <cassert>
#include "templates/03-strings/kmp.cpp"
#include "templates/03-strings/z-function.cpp"
#include "templates/03-strings/manacher.cpp"
#include "templates/03-strings/suffix-array.cpp"
#include "templates/03-strings/aho-corasick.cpp"
#include "templates/03-strings/suffix-automaton.cpp"

int main() {
    mt19937 rng(301);
    for (int trial = 0; trial < 300; ++trial) {
        string text(rng() % 45, 'a');
        for (char& ch : text) ch += rng() % 4;
        int n = text.size();
        z_function(text);
        prefix_function(text);
        build_sa(text);
        palindrome_radius(text, false);
        palindrome_radius(text, true);
        vector<int> suffixes(n);
        iota(suffixes.begin(), suffixes.end(), 0);
        sort(suffixes.begin(), suffixes.end(),
             [&](int a, int b) { return text.substr(a) < text.substr(b); });
        for (int i = 0; i < n; ++i) {
            int lcp = 0;
            while (i + lcp < n && text[lcp] == text[i + lcp]) ++lcp;
            if (i) assert(z[i] == lcp);
            int border = 0;
            for (int k = 1; k <= i; ++k)
                if (text.substr(0, k) == text.substr(i - k + 1, k)) border = k;
            assert(pi[i] == border && sa[i] == suffixes[i] && rk[sa[i]] == i);
            lcp = 0;
            if (i)
                while (max(sa[i], sa[i - 1]) + lcp < n &&
                       text[sa[i] + lcp] == text[sa[i - 1] + lcp])
                    ++lcp;
            assert(height[i] == lcp);
            for (int odd : {0, 1}) {
                int radius = odd;
                while (i - radius - !odd >= 0 && i + radius < n &&
                       text[i - radius - !odd] == text[i + radius])
                    ++radius;
                assert(rad[odd][i] == radius);
            }
        }
        sam_init();
        for (char ch : text) sam_extend(ch);
        sam_propagate();
        ac_init();
        vector<pair<string, int>> patterns;
        for (int j = 0; j < 20; ++j) {
            string p(1 + rng() % 8, 'a');
            for (char& ch : p) ch += rng() % 4;
            if (n && j % 2 == 0) p = text.substr(rng() % n, p.size());
            patterns.emplace_back(p, ac_insert(p));
        }
        ac_build();
        ac_count(text);
        for (auto [p, endpoint] : patterns) {
            vector<int> hits;
            for (int i = 0; i < n; ++i)
                if (text.compare(i, p.size(), p) == 0) hits.push_back(i);
            assert(kmp(text, p) == hits && ac_occ[endpoint] == (long long)hits.size());
            int node = 0;
            for (char ch : p)
                if (node != -1) node = sam[node].go[ch - 'a'];
            assert((node == -1 ? 0 : sam[node].occ) == (long long)hits.size());
        }
    }
}
