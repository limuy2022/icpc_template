#include <bits/stdc++.h>
using namespace std;
// 1) Schreier-Sims：求置换群阶数（0-based 置换生成元 gens）
vector<int> perm_mul(const vector<int>& a, const vector<int>& b) {
    vector<int> r(a.size());
    for (int i = 0; i < (int)a.size(); ++i) r[i] = a[b[i]];
    return r;
}
vector<int> perm_inv(const vector<int>& a) {
    vector<int> r(a.size());
    for (int i = 0; i < (int)a.size(); ++i) r[a[i]] = i;
    return r;
}
long long schreier_sims_order(int n, const vector<vector<int>>& gens) {
    vector<vector<vector<int>>> trans(n, vector<vector<int>>(n));
    vector<vector<vector<int>>> base_gens(n);
    vector<vector<int>> orb(n);
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    for (int i = 0; i < n; ++i) trans[i][i] = id, orb[i] = {i};
    function<bool(int, vector<int>)> sift = [&](int i, vector<int> g) -> bool {
        // 逐层消去当前点的像，使剩余置换固定此前的所有点。
        for (; i < n; ++i) {
            int x = g[i];
            if (trans[i][x].empty()) return false;
            g = perm_mul(perm_inv(trans[i][x]), g);
        }
        return true;
    };
    function<void(int, vector<int>)> insert = [&](int i, vector<int> g) {
        if (sift(i, g)) return;
        base_gens[i].push_back(g);
        queue<int> q;
        for (int x : orb[i]) q.push(x);
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (auto& h : base_gens[i]) {
                int y = h[x];
                if (trans[i][y].empty()) {
                    trans[i][y] = perm_mul(h, trans[i][x]);
                    orb[i].push_back(y), q.push(y);
                } else if (i + 1 < n) {
                    insert(i + 1,
                           perm_mul(perm_inv(trans[i][y]), perm_mul(h, trans[i][x])));
                }
            }
        }
    };
    for (auto& g : gens) insert(0, g);
    long long ord = 1;
    for (int i = 0; i < n; ++i) ord *= (long long)orb[i].size();
    return ord;
}
// 2) 杨氏矩阵 RSK 插入（行长度即前 k 条最长非降子序列长度和）
vector<vector<int>> rsk_tableau(const vector<int>& a) {
    vector<vector<int>> tab;
    for (int x : a) {
        int cur = x, placed = 0;
        for (auto& row : tab) {
            auto it = upper_bound(row.begin(), row.end(), cur);
            if (it == row.end()) {
                row.push_back(cur), placed = 1;
                break;
            }
            swap(*it, cur);
        }
        if (!placed) tab.push_back({cur});
    }
    return tab;
}
// 3) 格雷码编码与解码（0-based）
unsigned long long gray_encode(unsigned long long n) {
    return n ^ (n >> 1);
}
unsigned long long gray_decode(unsigned long long g) {
    unsigned long long n = 0;
    for (; g; g >>= 1) n ^= g;
    return n;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
