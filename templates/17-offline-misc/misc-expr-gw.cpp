#include <bits/stdc++.h>
using namespace std;
// 1) 递归下降表达式求值（支持整数、+ - * / () 与空格）
long long eval_expr(const string& s) {
    int pos = 0, len = (int)s.size();
    auto skip = [&]() {
        while (pos < len && s[pos] == ' ') ++pos;
    };
    // expr 处理加减，term 先算乘除，括号内重新进入 expr。
    function<long long()> expr, term, factor;
    factor = [&]() -> long long {
        skip();
        if (pos < len && s[pos] == '+') return ++pos, factor();
        bool neg = (pos < len && s[pos] == '-');
        if (neg) {
            ++pos, skip();
            if (pos < len && !isdigit((unsigned char)s[pos])) return -factor();
        }
        if (pos < len && s[pos] == '(') {
            ++pos;
            long long v = expr();
            return skip(), ++pos, v;
        }
        unsigned long long u = 0;
        while (pos < len && isdigit((unsigned char)s[pos]))
            u = u * 10 + (unsigned)(s[pos++] - '0');
        return neg ? (long long)(0ULL - u) : (long long)u;
    };
    term = [&]() -> long long {
        long long v = factor();
        while (true) {
            skip();
            if (pos < len && (s[pos] == '*' || s[pos] == '/')) {
                char op = s[pos++];
                long long r = factor();
                v = (op == '*') ? v * r : v / r;
            } else {
                break;
            }
        }
        return v;
    };
    expr = [&]() -> long long {
        long long v = term();
        while (true) {
            skip();
            if (pos < len && (s[pos] == '+' || s[pos] == '-')) {
                char op = s[pos++];
                long long r = term();
                v = (op == '+') ? v + r : v - r;
            } else {
                break;
            }
        }
        return v;
    };
    return expr();
}
// 2) Garsia-Wachs 算法（相邻石子合并最小代价，O(n^2)）
long long garsia_wachs(vector<long long> a) {
    long long ans = 0;
    while (a.size() > 1) {
        int k = (int)a.size() - 2;
        for (int i = 0; i + 2 < (int)a.size(); ++i)
            if (a[i] <= a[i + 2]) {
                k = i;
                break;
            }
        long long s = a[k] + a[k + 1];
        ans += s;
        a.erase(a.begin() + k, a.begin() + k + 2);
        int j = k - 1;
        while (j >= 0 && a[j] < s) --j;
        a.insert(a.begin() + (j + 1), s);
    }
    return ans;
}
#if __INCLUDE_LEVEL__ == 0 // PDF: hide
int main() {}
#endif // PDF: endhide
