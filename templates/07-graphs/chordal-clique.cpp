#include <bits/stdc++.h>
using namespace std;
// 1) 弦图最大势算法 MCS：判定弦图并求完美消除序列 peo（1-based，非弦图返回 false）
bool mcs_chordal(int n, const vector<vector<int>>& g, vector<int>& peo) {
    vector<int> lab(n + 1), vis(n + 1), pos(n + 1);
    vector<vector<int>> buk(n + 1);
    for (int i = 1; i <= n; ++i) buk[0].push_back(i);
    peo.assign(n + 1, 0);
    int best = 0;
    for (int i = n; i >= 1; --i) {
        int u = 0;
        while (!u) {
            while (!buk[best].empty() && vis[buk[best].back()]) buk[best].pop_back();
            if (!buk[best].empty())
                u = buk[best].back(), buk[best].pop_back();
            else
                --best;
        }
        vis[u] = 1, peo[i] = u, pos[u] = i;
        for (int v : g[u])
            if (!vis[v]) buk[++lab[v]].push_back(v), best = max(best, lab[v]);
    }
    vector<unordered_set<int>> adj(n + 1);
    for (int u = 1; u <= n; ++u)
        for (int v : g[u]) adj[u].insert(v);
    // 消去序中，找出排在 u 后的首个邻点，其余后继邻点须与它相邻。
    for (int i = 1; i <= n; ++i) {
        int u = peo[i], first_v = 0;
        for (int v : g[u])
            if (pos[v] > i && (!first_v || pos[v] < pos[first_v])) first_v = v;
        if (!first_v) continue;
        for (int v : g[u])
            if (pos[v] > pos[first_v] && !adj[first_v].count(v)) return false;
    }
    return true;
}
// 2) Bron-Kerbosch 最大团大小（0-based，n <= 64，adj[u] 为邻居 bitmask）
int max_clique_bk(int n, const vector<unsigned long long>& adj) {
    int ans = 0;
    function<void(unsigned long long, unsigned long long, unsigned long long, int)>
        dfs = [&](unsigned long long R, unsigned long long P, unsigned long long X,
                  int sz) {
            if (!P && !X) {
                ans = max(ans, sz);
                return;
            }
            // 即使选完候选集也无法改进答案，就不用继续分支。
            if (sz + __builtin_popcountll(P) <= ans) return;
            unsigned long long ux = P | X;
            int u = __builtin_ctzll(ux);
            unsigned long long cand = P & ~adj[u];
            while (cand) {
                int v = __builtin_ctzll(cand);
                unsigned long long bit = 1ULL << v;
                dfs(R | bit, P & adj[v], X & adj[v], sz + 1);
                P ^= bit, X |= bit, cand ^= bit;
            }
        };
    unsigned long long all = (n == 64 ? ~0ULL : (1ULL << n) - 1);
    dfs(0, all, 0, 0);
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
