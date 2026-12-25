#include <bits/stdc++.h>
using namespace std;
// 非负压位高精度整数（压 9 位 BASE = 1e9，支持加、减、乘、单精度除模、比较）
struct BigInt {
    static constexpr int BASE = 1000000000;
    // 低位块在前，每块存 9 位十进制数，空数组表示 0。
    vector<int> d;
    BigInt(long long v = 0) {
        for (; v > 0; v /= BASE) d.push_back((int)(v % BASE));
    }
    BigInt(const string& s) { // 非负整数，允许前导 '+'
        int bg = !s.empty() && s[0] == '+';
        for (int i = (int)s.size(); i > bg; i -= 9)
            d.push_back(stoi(s.substr(max(bg, i - 9), min(9, i - bg))));
        trim();
    }
    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
    }
    string str() const {
        if (d.empty()) return "0";
        string s = to_string(d.back());
        for (int i = (int)d.size() - 2; i >= 0; --i) {
            string t = to_string(d[i]);
            s += string(9 - t.size(), '0') + t;
        }
        return s;
    }
    bool operator<(const BigInt& o) const {
        if (d.size() != o.d.size()) return d.size() < o.d.size();
        for (int i = (int)d.size() - 1; i >= 0; --i)
            if (d[i] != o.d[i]) return d[i] < o.d[i];
        return false;
    }
    BigInt operator+(const BigInt& o) const {
        BigInt r;
        int n = max((int)d.size(), (int)o.d.size());
        long long c = 0;
        for (int i = 0; i < n || c; ++i) {
            long long s =
                c + (i < (int)d.size() ? d[i] : 0) + (i < (int)o.d.size() ? o.d[i] : 0);
            r.d.push_back((int)(s % BASE)), c = s / BASE;
        }
        return r;
    }
    BigInt operator-(const BigInt& o) const { // 要求 *this >= o
        BigInt r = *this;
        long long c = 0;
        for (int i = 0; i < (int)o.d.size() || c; ++i) {
            long long v = r.d[i] - c - (i < (int)o.d.size() ? o.d[i] : 0);
            c = v < 0 ? (v += BASE, 1) : 0;
            r.d[i] = (int)v;
        }
        return r.trim(), r;
    }
    BigInt operator*(const BigInt& o) const {
        BigInt r;
        r.d.assign(d.size() + o.d.size(), 0);
        for (int i = 0; i < (int)d.size(); ++i) {
            long long c = 0;
            for (int j = 0; j < (int)o.d.size() || c; ++j) {
                long long cur =
                    r.d[i + j] + c + (j < (int)o.d.size() ? 1LL * d[i] * o.d[j] : 0);
                r.d[i + j] = (int)(cur % BASE), c = cur / BASE;
            }
        }
        return r.trim(), r;
    }
    pair<BigInt, int> divmod(int v) const {
        BigInt q;
        q.d.resize(d.size());
        long long rem = 0;
        for (int i = (int)d.size() - 1; i >= 0; --i) {
            long long cur = rem * BASE + d[i];
            q.d[i] = (int)(cur / v), rem = cur % v;
        }
        return q.trim(), make_pair(q, (int)rem);
    }
};
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
