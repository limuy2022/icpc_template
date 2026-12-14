#include <bits/stdc++.h>
using namespace std;
#include "suffix-automaton.cpp"

int main() { // PDF: body
    SAM::init();
    for (char c : string("ababa")) SAM::extend(c);
    long long distinct = 0;
    // 同一状态中每种长度对应一个不同子串。
    for (int v = 2; v <= SAM::sz; ++v)
        distinct += SAM::len[v] - SAM::len[SAM::fa[v]]; // 9
    SAM::propagate();
    int v = 1;
    for (char c : string("aba")) {
        v = SAM::ch[v][c - 'a'];
        if (!v) break;
    }
    long long hits = SAM::occ[v]; // 2
    if (distinct != 9 || hits != 2) return 1;
}
