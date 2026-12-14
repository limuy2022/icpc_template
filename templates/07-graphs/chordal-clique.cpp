#include <bits/stdc++.h>
using namespace std;
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
#include "../02-common/forward-star.cpp"
#endif // PDF: endhide
// 1) 弦图最大势算法 MCS：判定弦图并求完美消除序列 peo（1-based，非弦图返回 false）
bool mcs_chordal(const Graph& g, int peo[]) {
    static int lab[GN], pos[GN], head[GN], to[GN + GA], nxt[GN + GA];
    int n = g.n, tot = 0, best = 0;
    fill_n(head, n + 1, 0), fill_n(pos + 1, n, 0), fill_n(lab + 1, n, 0);
    // 每条边至多触发一次升桶。旧记录等顶点出队后跳过。
    auto push = [&](int u) {
        int k = lab[u];
        to[++tot] = u, nxt[tot] = head[k], head[k] = tot;
        best = max(best, k);
    };
    for (int u = 1; u <= n; u++) push(u);
    for (int i = n; i; i--) {
        while (!head[best] || pos[to[head[best]]]) {
            if (head[best])
                head[best] = nxt[head[best]];
            else
                --best;
        }
        int u = peo[i] = to[head[best]];
        pos[u] = i;
        for (int e = g.head[u]; e; e = g.line[e].next) {
            int v = g.line[e].v;
            if (!pos[v]) ++lab[v], push(v);
        }
    }
    // 按首个后继邻点分组，统一打标检查其余后继，复用桶头与链指针。
    fill_n(head + 1, n, 0), fill_n(lab + 1, n, 0);
    for (int u = 1; u <= n; u++) {
        int p = 0;
        for (int e = g.head[u]; e; e = g.line[e].next) {
            int v = g.line[e].v;
            if (pos[v] > pos[u] && (!p || pos[v] < pos[p])) p = v;
        }
        if (p) nxt[u] = head[p], head[p] = u;
    }
    for (int p = 1; p <= n; p++) {
        for (int e = g.head[p]; e; e = g.line[e].next) lab[g.line[e].v] = p;
        for (int u = head[p]; u; u = nxt[u])
            for (int e = g.head[u]; e; e = g.line[e].next) {
                int v = g.line[e].v;
                if (pos[v] > pos[p] && lab[v] != p) return false;
            }
    }
    return true;
}
// 2) Bron-Kerbosch 最大团大小（0-based，n <= 64，adj[u] 为邻居 bitmask）
int max_clique_bk(int n, const unsigned long long adj[]) {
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
