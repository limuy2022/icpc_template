#include <bits/stdc++.h>
using namespace std;
// k-ary Huffman: returns {min WPL, min max-depth}
pair<long long, int> huffman(const vector<long long>& w, int k = 2) {
    using P = pair<long long, int>; // (weight, depth)
    priority_queue<P, vector<P>, greater<P>> pq;
    for (long long x : w) pq.push({x, 0});
    if (k < 2) return {-1, -1};
    if (pq.size() <= 1) return {0, 0};
    if (k > (int)w.size()) k = (int)w.size(); // 叉数超点数时一次合并完即可
    // 每合并一次少 k-1 个节点，先补零权叶使最后恰剩一个根。
    int rem = (pq.size() - 1) % (k - 1);
    if (rem)
        for (int i = 0; i < k - 1 - rem; ++i) pq.push({0, 0});
    long long cost = 0;
    while (pq.size() > 1) {
        long long sum = 0;
        int dep = 0;
        for (int i = 0; i < k; ++i) {
            auto [v, d] = pq.top();
            pq.pop();
            sum += v;
            dep = max(dep, d + 1);
        }
        cost += sum;
        pq.push({sum, dep});
    }
    return {cost, pq.top().second};
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
