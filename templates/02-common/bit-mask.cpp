#include <bits/stdc++.h>
using namespace std;

int main() { // PDF: body
    unsigned long long m = 0b101100ULL;
    int cnt = __builtin_popcountll(m); // popcount: 3
    int lo = __builtin_ctzll(m); // trailing zeros (m > 0): 2
    int hi = 63 - __builtin_clzll(m); // highest set bit (m > 0): 5
    unsigned long long lowbit = m & -m; // lowest set bit: 4
    // iterate all non-empty submasks of m
    int sub_cnt = 0;
    // 减一后清掉掩码外的位，降序枚举非空子集，到 0 即停。
    for (unsigned long long s = m; s; s = (s - 1) & m) ++sub_cnt;
    if (cnt != 3 || lo != 2 || hi != 5 || lowbit != 4 || sub_cnt != 7) return 1;
}
