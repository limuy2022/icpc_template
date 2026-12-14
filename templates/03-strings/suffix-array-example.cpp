#include <bits/stdc++.h>
using namespace std;
#include "suffix-array.cpp"

int main() { // PDF: body
    string s = "banana";
    build_sa(s);
    // sa = {5, 3, 1, 0, 4, 2}; height = {0, 1, 3, 0, 0, 2}
    long long n = (long long)s.size();
    // 每个后缀与字典序前驱的公共前缀已被计过，减去这部分。
    long long distinct = n * (n + 1) / 2 - accumulate(height, height + n, 0LL);
    int longest_repeat = n == 0 ? 0 : *max_element(height, height + n);
    // distinct = 15; longest_repeat = 3
}
