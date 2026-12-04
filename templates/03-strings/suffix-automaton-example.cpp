#include <bits/stdc++.h>
using namespace std;
#include "suffix-automaton.cpp"

int main() { // PDF: body
    sam_init();
    for (char c : string("ababa")) sam_extend(c);
    long long distinct = 0;
    for (int v = 2; v <= sam_sz; ++v) distinct += sam_len[v] - sam_len[sam_fa[v]]; // 9
    sam_propagate();
    int v = 1;
    for (char c : string("aba")) {
        v = sam_ch[v][c - 'a'];
        if (!v) break;
    }
    long long hits = sam_occ[v]; // 2
    if (distinct != 9 || hits != 2) return 1;
}
